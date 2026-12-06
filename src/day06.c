#include "advent.h"

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define ID_MAX 2048

struct Vertex {
	int degree;
	int neighbors[4];
};

struct Point { int x; int y; };

struct Input {
	const char *edges;
	const struct Point points[4]; // 1-based.
	const int target;
};

EMBED(input_real, "data/day06.txt");
EMBED(input_ex1, "data/day06_ex1.txt");
const struct Input inputs[] = {
	{ input_real, { {}, { 47, 30 }, { 29, 59 }, { 56, 35 } }, 2026 },
	{ input_ex1,  { {}, { 11, 20 }, { 10, 22 }, { 12, 20 } },    7 },
};

int main(int argc, char **argv) {
	int choice = 0;
	if (argc >= 2) sscanf(argv[1], "%d", &choice);
	const struct Input input = inputs[choice];
	FILE *in = fmemopen((void *)input.edges, strlen(input.edges), "r");

	struct Vertex graph[ID_MAX] = {};

	struct Vertex tmp = {};
	int id, max_id = 0;
	while ((tmp.degree = fscanf(in, " %d-%d,%d,%d,%d", &id, &tmp.neighbors[0], &tmp.neighbors[1], &tmp.neighbors[2], &tmp.neighbors[3]) - 1) > 0) {
		if (id > max_id) max_id = id;

		for (int i = 0; i < tmp.degree; i++) {
			int t = tmp.neighbors[i];
			graph[id].neighbors[graph[id].degree++] = t;
			graph[t].neighbors[graph[t].degree++] = id;
		}
	}

	// BFS from each corner to find center.
	int n = max_id + 1, nc = 0;
	int (*distance)[n] = calloc(4, sizeof(int[n]));
	int queue[n];
	for (int s = 0; s < n; s++) {
		if (graph[s].degree != 2) continue;
		int *d = distance[nc++];
		int *back = queue; *back++ = s;
		for (int *front = queue; front < back; front++) {
			struct Vertex *v = &graph[*front];
			for (int i = 0; i < v->degree; i++) {
				int t = v->neighbors[i];
				if (t == s || d[t]) continue;
				d[t] = d[*front] + 1;
				*back++ = t;
			}
		}
	}

	// Center has the minimum eccentricity.
	int best = n;
	for (int v = 0; v < n; v++) {
		if (!graph[v].degree) continue; // ID range is not contiguous.
		int e = 0;
		for (int c = 0; c < 4; c++) if (distance[c][v] > e) e = distance[c][v];
		if (e < best) best = e, id = v;
	}

	// We need only 3 corners to pinpoint the mystery vertex.
	// Assumes the given points don't lie on the same diagonal.
	int *bl = 0, *br = 0, *tl = 0;
	struct Point r1 = input.points[1], r2 = input.points[2], r3 = input.points[3];
	for (int c = 0; c < 4; c++) {
		int *d = distance[c], d21 = d[2] - d[1], d31 = d[3] - d[1];
		int dx2 = r2.x - r1.x, dy2 = r2.y - r1.y, dx3 = r3.x - r1.x, dy3 = r3.y - r1.y;
		     if (d21 ==  dx2 + dy2 && d31 ==  dx3 + dy3) bl = d;
		else if (d21 == -dx2 + dy2 && d31 == -dx3 + dy3) br = d;
		else if (d21 ==  dx2 - dy2 && d31 ==  dx3 - dy3) tl = d;
	}

	int t = input.target;
	int x = r1.x + (bl[t] - br[t] - bl[1] + br[1]) / 2;
	int y = r1.y + (bl[t] - tl[t] - bl[1] + tl[1]) / 2;

	printf("A: %d\nB: %d,%d\n", id, x, y);

	return 0;
}
