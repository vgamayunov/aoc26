#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Each line has a zero padding word so unaligned windows can cross its end.
static uint64_t window(const uint64_t *bits, size_t start)
{
	unsigned shift = start % 64;
	bits += start / 64;
	return shift ? (bits[0] >> shift) | (bits[1] << (64 - shift)) : bits[0];
}

static unsigned long long squares(char **grid, size_t height, size_t width)
{
	size_t rw = width / 64 + 2, cw = height / 64 + 2;
	uint64_t *rows = calloc(height, rw * sizeof(*rows));
	uint64_t *cols = calloc(width, cw * sizeof(*cols));
	if ((!rows && height) || (!cols && width)) { perror("bitsets"); exit(1); }
	for (size_t y = 0; y < height; y++)
		for (size_t x = 0; x < width; x++)
			if (grid[y][x] == '#') {
				rows[y * rw + x / 64] |= UINT64_C(1) << (x % 64);
				cols[x * cw + y / 64] |= UINT64_C(1) << (y % 64);
			}

	unsigned long long total = 0;
	for (size_t y = 0; y < height; y++) {
		for (size_t x = 0; x < width; x++) {
			if (grid[y][x] != '#') continue;
			for (size_t dy = 0; dy <= x && dy < height - y; dy++) {
				size_t r = y + dy, left = x - dy;
				// From the top, (dx,dy) goes right and (-dy,dx) goes left.
				// Match both neighbors for 64 positive dx values at once.
				for (size_t d = 1; d < width - x && d < height - r; d += 64) {
					uint64_t hits = window(rows + r * rw, x + d) &
					                window(cols + left * cw, y + d);
					while (hits) {
						size_t dx = d + __builtin_ctzll(hits);
						if (dx >= height - r) break;
						total += grid[r + dx][left + dx] == '#';
						hits &= hits - 1;
					}
				}
			}
		}
	}
	free(cols);
	free(rows);
	return total;
}

int main(void)
{
	FILE *f = fopen("input", "r");
	if (!f) { perror("input"); return 1; }

	char **rows = NULL;
	size_t height = 0, width = 0, capacity = 0;
	for (;;) {
		char *line = NULL;
		size_t len = 0;
		ssize_t n = getline(&line, &len, f);
		if (n < 0) {
			free(line);
			if (!feof(f) || ferror(f)) { perror("input"); return 1; }
			break;
		}
		if (line[n - 1] == '\n') n--;
		if (!height) width = n;
		if ((size_t)n != width) { fputs("Uneven grid\n", stderr); return 1; }
		if (height == capacity) {
			capacity = capacity ? 2 * capacity : 16;
			char **next = reallocarray(rows, capacity, sizeof(*rows));
			if (!next) { perror("rows"); return 1; }
			rows = next;
		}
		rows[height++] = line;
	}
	fclose(f);
	printf("Number of squares: %llu\n", squares(rows, height, width));
	for (size_t y = 0; y < height; y++) free(rows[y]);
	free(rows);
	return 0;
}
