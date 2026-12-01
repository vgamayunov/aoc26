#include <stdio.h>
#include <stdlib.h>

#define MAX_VALUE 10000

int main()
{
	char buf[128];
	int items[MAX_VALUE] = {0};
	int i;
	int maxval = 0;
	int maxcount = 0;

	FILE *f = fopen("input", "r");
	while (fgets(buf, sizeof(buf), f)) {
		int id = strtol(buf, NULL, 10);
		if (id < 0 || id >= MAX_VALUE) {
			printf("ERROR: Item out of range: %d (MAX_VALUE = %d)\n", id, MAX_VALUE);
			exit(1);
		}
		items[id] ++;
		if (id > maxval) maxval = id;
		if (items[id] > maxcount) maxcount = items[id];
	}
	fclose(f);

	int a = maxcount, va = 0;
	int b = maxcount, vb = 0;
	int c = maxcount, vc = 0;
	for (i=0; i<=maxval; i++) {
		if (items[i] > 0) {
			if (items[i] < a) {
				c = b; vc = vb;
				b = a; vb = va;
				a = items[i]; va = i;
			}
			else if (items[i] < b) {
				c = b; vc = vb;
				b = items[i]; vb = i;
			}
			else if (items[i] < c) {
				c = items[i]; vc = i;
			}
		}
	}

	printf("[%d,%d,%d] values [%d,%d,%d] => %d\n", a, b, c, va, vb, vc, va*vb*vc);

	return 0;
}

