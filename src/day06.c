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

bool is_adjacent(const struct Vertex *v, int id) {
	for (int i = 0; i < v->degree; i++) {
		if (v->neighbors[i] == id) return true;
	}

	return false;
}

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

		struct Vertex *u = &graph[id];

		for (int i = 0; i < tmp.degree; i++) {
			int t = tmp.neighbors[i];
			struct Vertex *v = &graph[t];
			if (!is_adjacent(u, t)) u->neighbors[u->degree++] = t;
			if (!is_adjacent(v, id)) v->neighbors[v->degree++] = id;
		}
	}

	int max_vertices = max_id + 1;
	// Heap-allocated since it blows the stack.
	int (*distance)[max_vertices] = calloc(max_vertices, sizeof(int[max_vertices]));
	int eccentricity[max_vertices] = {};
	int queue[max_vertices], *back;

	// All-pairs shortest path using repeated BFS.
	// Also find eccentricity (maximum distance to any vertex) of each vertex.
	for (int s = 0; s <= max_id; s++) {
		struct Vertex *u = &graph[s];
		if (!u->degree) continue; // ID range is not contiguous.
		back = queue; *back++ = s;

		for (int *front = queue; front < back; front++) {
			struct Vertex *v = &graph[*front];
			for (int i = 0; i < v->degree; i++) {
				int t = v->neighbors[i];
				if (s == t || distance[s][t]) continue;
				int d = distance[s][t] = distance[s][*front] + 1;
				if (d > eccentricity[s]) eccentricity[s] = d;
				*back++ = t;
			}
		}
	}

	// Center has the minimum eccentricity.
	for (int i = 0; i <= max_id; i++) {
		if (!eccentricity[i]) continue;
		if (eccentricity[i] < eccentricity[id]) id = i;
	}

	// We need only 3 corners to pinpoint the mystery vertex.
	// Assumes the given points don't lie on the same diagonal.
	int bl = 0, br = 0, tl = 0;
	struct Point r1 = input.points[1], r2 = input.points[2], r3 = input.points[3];
	for (int i = 0; i <= max_id; i++) {
		if (graph[i].degree != 2) continue;

		int d1 = distance[i][1], d2 = distance[i][2], d3 = distance[i][3];

		     if (d2 - d1 ==  (r2.x - r1.x) + (r2.y - r1.y)
			  && d3 - d1 ==  (r3.x - r1.x) + (r3.y - r1.y)) bl = i;
		else if (d2 - d1 == -(r2.x - r1.x) + (r2.y - r1.y)
			  && d3 - d1 == -(r3.x - r1.x) + (r3.y - r1.y)) br = i;
		else if (d2 - d1 ==  (r2.x - r1.x) - (r2.y - r1.y)
			  && d3 - d1 ==  (r3.x - r1.x) - (r3.y - r1.y)) tl = i;
	}

	int *dt = distance[input.target], *dr = distance[1];
	int x = r1.x + (dt[bl] - dt[br] - dr[bl] + dr[br]) / 2;
	int y = r1.y + (dt[bl] - dt[tl] - dr[bl] + dr[tl]) / 2;

	printf("A: %d\nB: %d,%d\n", id, x, y);

	return 0;
}
