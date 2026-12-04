#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

ssize_t solve(const char *code, size_t n) {
	char buf[n * 2];

	for (size_t i = 1; i < n; i++) {
		// Copy since we mutate to propagate wildcard assignments.
		char *end = stpncpy(buf, code, n);
		// End-pad with wildcards.
		// Ignores instructions that would be cut off (like with rgbrgbrgbr).
		memset(end, '?', n);

		bool valid = true;
		for (size_t j = 0; valid && j < n; j++) {
			// Wraparound + account for garbage.
			// k: rgbrgbrgbr??
			//    j: rgbrgbrgbr
			int k = (i + j) % (n + i - n % i);
			     if (buf[k] == '?') buf[k] = buf[j];
			else if (buf[j] == '?') buf[j] = buf[k];

			valid = buf[j] == buf[k];
		}
		if (valid) return i;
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
