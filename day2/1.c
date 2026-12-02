#include <stdio.h>
#include <string.h>

int seq_index(char c)
{
	char *sequence = "roygbv";
	int i;
	for (i=0; i<strlen(sequence); i++) {
		if (c == sequence[i]) return i;
	}
	printf("Unexpected character: %c\n", c);
}

int main()
{
	char program[10000];
	char *c;
	int pos=0, prev=0;
	FILE *f = fopen("input", "r");
	fgets(program, sizeof(program), f);
	for (c = program; *c; c++) {
		if (*c == '\n') break;
		int next = seq_index(*c);
		pos += next-prev;
		if (next <= prev) pos += 6;
		prev = next;
	}
	printf("Result: %d\n", pos);
	return 0;
}

