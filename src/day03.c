#include <stdio.h>

#define MAX_N 256
#define LEN(a) ((int)(sizeof(a) / sizeof(a[0])))

int main(void) {
	// Dope arrays for tile treeness and tree locations.
	char is_tree[MAX_N * MAX_N] = { 0 };
	int trees[MAX_N * MAX_N];
	int h = 0, n = 0, m = 0;

	// Parsing shenanigans.
	for (int x = 1; n < LEN(is_tree); ) switch (getchar())
	{
		case '\n': h += x; x = 0;                        break;
		case EOF:  h += x; x = 0;                        goto ooga;
		case '#':  x = 1; is_tree[trees[m++] = n++] = 1; break;
		case '.':  x = 1; n++;                           break;
	}

	printf("Increase MAX_N plz\n");
	return 1;

ooga:
	// Assume yo mama (refridgerator-shaped).
	int w = n / h;
	int aligned_count = 0, rotated_count = 0;

	for (int i = 0; i < m - 4; i++) {
		int tl = trees[i];
		int r = tl / w, c = tl % w;

		for (int j = 1, tr = trees[i + j]; i + j < m; tr = trees[i + ++j])
		{
			// Avoid double-counting.
			if (tr % w <= c) continue;

			int d = tr - tl;
			int dy = d / w, dx = d % w;
			if (c < dy) continue;

			int bl = (r + dx) * w + c - dy, br = bl + d;
			if (br >= LEN(is_tree) || !is_tree[bl] || !is_tree[br]) continue;

			aligned_count += tr / w == r;
			rotated_count += 1;
		}
	}

	printf("A: %d\nB: %d\n", aligned_count, rotated_count);
	return 0;
}
