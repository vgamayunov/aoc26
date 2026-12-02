#include <stdio.h>
#include <string.h>

int main()
{
	char *sequence = "rvbgyo";
	char program[10000];
	int pos = 0;
	int last_letter = 0;
	FILE *f = fopen("input", "r");
	fgets(program, sizeof(program), f);

	for (int i=0; i<strlen(sequence); i++) {
		char c = sequence[i];
		int count = 0;
		for (int j=0; j<strlen(program); j++)
			if (program[j] == c) count++;
		pos += count*6;
		if (count>0) last_letter = i;
	}
	pos -= last_letter;
	printf("Result: %d\n", pos);
	return 0;
}

