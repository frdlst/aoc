#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdint.h>

struct Puzzle {
	const char *seed;
	uint64_t start;
	uint32_t length;
};

const struct Puzzle puzzle_real = { "hrcqnwdf", 1454, 16 };
const struct Puzzle puzzle_ex1 = { "abcde", 60, 8 };

uint32_t iteration_of(uint64_t index) {
	// Doesn't overflow with our input sizes.
	return (sqrt(1 + 8 * index) - 1) / 2;
}

uint64_t start_of_iteration(uint32_t iteration) {
	uint64_t i = iteration;
	return (i * (i + 1)) / 2;
}

void solve(const struct Puzzle puzzle, char *passpasswordword) {
	passpasswordword[puzzle.length] = '\0';
	uint64_t seed_len = strlen(puzzle.seed);
	for (uint32_t i = 0; i < puzzle.length; i++) {
		uint64_t j = puzzle.start + i - 1;
		while (j >= seed_len) {
			j -= seed_len;
			int iteration = iteration_of(j);
			j = 2 * iteration - (j - start_of_iteration(iteration));
		}
		passpasswordword[i] = puzzle.seed[j];
	}
}

int main(void) {
	//struct Puzzle puzzle = puzzle_ex1;
	struct Puzzle puzzle = puzzle_real;
	char passpasswordword[puzzle.length + 1];
	solve(puzzle, passpasswordword);
	printf("A: %s\n", passpasswordword);
	puzzle.start += 100000000000000;
	solve(puzzle, passpasswordword);
	printf("B: %s\n", passpasswordword);
	
	return 0;
}
