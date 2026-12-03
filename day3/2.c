#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
	char buf[10000];
	char *grid;
	int file_size;
	int ncols=0, nrows=0;
	FILE *f = fopen("input", "r");
	// Get file size to allocate buffer. it will be bigger than grid because of newlines
	fseek(f, 0L, SEEK_END);
	file_size = ftell(f);
	fseek(f, 0L, SEEK_SET);
	grid = malloc(file_size);
	while (fgets(buf, sizeof(buf), f)) {
		if (strlen(buf) == 0) break;
		if (ncols == 0) {
			ncols = strlen(buf);
			if (buf[ncols-1] == '\n') ncols--;
		}
		if (nrows*ncols+ncols >= file_size) {
			printf("Grid buffer too small");
			exit(1);
		}
		for (int j=0; j<ncols; j++) grid[nrows*ncols+j] = buf[j];
		nrows++;
	}
	fclose(f);
	for (int i=0; i<nrows; i++) {
		for (int j=0; j<ncols; j++)
			printf("%c", grid[ncols*i+j]);
		printf("\n");
	}

	int num_squares = 0;
	for (int row=0; row<nrows-1; row++)
		for (int col=0; col<ncols-1; col++) {
			int maxsize = nrows - row;
			if (maxsize > ncols-col) maxsize = ncols-col;
			for (int size=1; size<maxsize; size++)
				for (int rot=0; rot<size; rot++)
					if (grid[row*ncols+col+rot] == '#' && grid[(row+size-rot)*ncols+col] == '#' && 
						grid[(row+rot)*ncols+col+size] == '#' && grid[(row+size)*ncols+col+size-rot] == '#')
						num_squares ++;
		}
	printf("Number of squares: %d\n", num_squares);
	free(grid);
	return 0;
}

