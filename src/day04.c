#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ssize_t solve(const char *code, size_t n) {
	char seen[n];

	for (size_t i = 1; i < n; i++) {
		memcpy(seen, code, i);
		size_t j = i;
		for (; j < n; j++) {
			char *s = &seen[j % i];
			if (*s == '?') *s = code[j];
			else if (code[j] != '?' && code[j] != *s) break;
		}
		if (j == n) return i;
	}

	return n;
}

#define MAX_N 32768

int main(void) {
	size_t ls, acount = 0;
	char buf[MAX_N], *end = buf, *line = NULL;
	ssize_t len;

	while ((len = getline(&line, &ls, stdin)) != -1) {
		if (line[--len] != '\n') len++;
		if (buf + MAX_N - end < len) {
			printf("Increase MAX_N plz\n");
			return 1;
		}
		end = stpncpy(end, line, len);
		ssize_t n = solve(line, len);
		//printf("%-10.*s -> %zu\n", (int)len, line, n);
		acount += n;
	}

	free(line);

	printf("A: %zu\nB: %zu\n", acount, solve(buf, end - buf));
	return 0;
}
