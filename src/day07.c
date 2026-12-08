#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EPSILON 1e-9

enum ConstraintType { AT, OFFSET, BETWEEN };

struct Constraint {
	enum ConstraintType type;
	int w, x, y, z;
};

int unknowns[3000], m = 1;

int cmp_int(const void *a, const void *b) {
    int int_a = *(const int *)a;
    int int_b = *(const int *)b;
    return (int_a > int_b) - (int_a < int_b);
}

int index_of_unknown(int location) {
	return (int *)bsearch(&location, unknowns, m, sizeof(int), cmp_int) - unknowns;
}

// Bijective base-26 to integer.
int bb26toi(const char *str) {
	int result = 0;
	for (int p = 1; *str; str++, p *= 26) {
		result += (*str - 'A' + 1) * p;
	}
	return result;
}

int main(void) {
	int n = 0, max_unknowns = 0;
	struct Constraint constraints[1000];

	char location[32], hint[32], left[32], right[32];
	while (scanf(" %31s is %31[^\n]", location, hint) == 2) {
		struct Constraint *constraint = &constraints[n++];
		constraint->w = unknowns[max_unknowns++] = bb26toi(location);
		if (sscanf(hint, "at %d,%d", &constraint->x, &constraint->y) == 2) {
			constraint->type = AT;
		} else if (sscanf(hint, "%d,%d from %s", &constraint->x, &constraint->y, left)) {
			constraint->type = OFFSET;
			constraint->z = unknowns[max_unknowns++] = bb26toi(left);
		} else if (sscanf(hint, "between %s and %s", left, right)) {
			constraint->type = BETWEEN;
			constraint->x = unknowns[max_unknowns++] = bb26toi(left);
			constraint->y = unknowns[max_unknowns++] = bb26toi(right);
		} else {
			printf("What does '%s is %s' mean?\n", location, hint);
			return 1;
		}
	}

	// Sort and deduplicate.
	qsort(unknowns, max_unknowns, sizeof(int), cmp_int);
	for (int i = 1; i < max_unknowns; i++) if (unknowns[i] != unknowns[i - 1]) unknowns[m++] = unknowns[i];

	// Prepare matrix for elimination.
	// Rows get their own buffer for fast swapping.
	double *matrix[n], *rows = calloc(n * (m + 2), sizeof *rows);
	for (int i = 0; i < n; i++) {
		struct Constraint *constraint = &constraints[i];
		double *row = matrix[i] = &rows[i * (m + 2)];
		double *bs = &row[m];
		switch (constraint->type) {
		case AT:
			row[index_of_unknown(constraint->w)] = 1;
			bs[0] = constraint->x;
			bs[1] = constraint->y;
			break;
		case OFFSET:
			row[index_of_unknown(constraint->w)] = 1;
			row[index_of_unknown(constraint->z)] = -1;
			bs[0] = constraint->x;
			bs[1] = constraint->y;
			break;
		case BETWEEN:
			row[index_of_unknown(constraint->w)] = 2;
			row[index_of_unknown(constraint->x)] = -1;
			row[index_of_unknown(constraint->y)] = -1;
		}
	}

	// Forward eliminate:
	int pivots[n];
	memset(pivots, ~0, sizeof pivots);
	for (int r = 0, c = 0; r < n && c < m; c++) {
		int p = r;
		for (int i = r + 1; i < n; i++) if (fabs(matrix[i][c]) > fabs(matrix[p][c])) p = i;
		if (fabs(matrix[p][c]) < EPSILON) continue;

		double *tmp = matrix[p];
		matrix[p] = matrix[r];
		matrix[r] = tmp;

		for (int i = r + 1; i < n; i++) {
			if (fabs(matrix[i][c]) < EPSILON) continue;
			double f = matrix[i][c] / matrix[r][c];
			for (int j = c; j < m + 2; j++) matrix[i][j] -= f * matrix[r][j];
		}

		pivots[r++] = c;
	}

	// Back substitute:
	double xs[m] = {}, ys[m] = {};
	for (int r = n - 1; r >= 0; r--) {
		int c = pivots[r];
		if (c == -1) continue;

		double *bs = &matrix[r][m];
		xs[c] = bs[0], ys[c] = bs[1];
		for (int i = c + 1; i < m; i++) {
			xs[c] -= matrix[r][i] * xs[i];
			ys[c] -= matrix[r][i] * ys[i];
		}
		xs[c] /= matrix[r][c];
		ys[c] /= matrix[r][c];
	}

	const int shovel = index_of_unknown(bb26toi("SHOVEL")), barrel = index_of_unknown(bb26toi("X"));
	printf("A: %.0f,%.0f\nB: %.0f,%.0f\n", xs[shovel], ys[shovel], xs[barrel], ys[barrel]);

	return 0;
}
