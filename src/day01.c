#include <stdio.h>
#include <stdlib.h> // Uh oh, stinky!

int freq[999] = { 0 };

int cmp(const void *a, const void *b) {
	int i = *(const int *)a, j = *(const int *)b;
	// Who cares about integer overflow?
	return freq[i] - freq[j];
}

int main(void) {
	int id, ids[999], n = 0;

	while (scanf("%d", &id) == 1) if (!freq[id]++) ids[n++] = id;

	qsort(ids, n, sizeof(int), cmp);

	printf("A: %d * %d * %d = %d\n", ids[n - 3], ids[n - 2], ids[n - 1], ids[n - 3] * ids[n - 2] * ids[n - 1]);
	printf("B: %d * %d * %d = %d\n", ids[0], ids[1], ids[2], ids[0] * ids[1] * ids[2]);

	return 0;
}
