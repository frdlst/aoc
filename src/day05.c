#include <stdio.h>
#include <string.h>

struct Arg {
	int number;
	int alternate;
};

struct Button {
	int (*operation)(int, struct Arg);
	struct Arg arg;
};

int append(int n, struct Arg arg) {
	return n * 10 + arg.number;
}

int multiply(int n, struct Arg arg) {
	return n * arg.number;
}

int divide(int n, struct Arg arg) {
	return n / arg.number;
}

int substitute(int n, struct Arg arg) {
	int result = 0;
	for (int p = 1; n > 0 || p == 1; p *= 10, n /= 10) {
		int d = n % 10;
		result += p * (d == arg.number ? arg.alternate : d);
	}
	return result;
}

int octal(int n, struct Arg arg) {
	(void)arg;
	int result = 0;
	for (int p = 1; n > 0; p *= 10, n /= 8) {
		result += p * (n % 8);
	}
	return result;
}

int backspace(int n, struct Arg arg) {
	(void)arg;
	return n / 10;
}

int main(void) {
	const char* input = "[*7] [*8] [bksp] [0->1] [1->9] [oct] [8] [/2] [9]";
	//const char* input = "[9] [*9] [/2] [1->9] [oct] [bksp]";

	int nbuttons = 0;
	struct Button buttons[10];
	
	char buf[5];
	for (int n; sscanf(input, " [%4[^]]]%n", buf, &n) > 0; input += n) {
		struct Button *button = &buttons[nbuttons++];
		struct Arg *arg = &button->arg;

		switch (buf[0]) {
		case '*': button->operation = multiply; sscanf(buf + 1, "%d", &arg->number); break;
		case '/': button->operation = divide;   sscanf(buf + 1, "%d", &arg->number); break;
		case 'o': button->operation = octal;     break;
		case 'b': button->operation = backspace; break;
		default:  button->operation = sscanf(buf, "%d->%d", &arg->number, &arg->alternate) == 1
				                    ? append
								    : substitute;
		}
	}

	// Largest 4-digit number = 9999
	int presses[10000];
	memset(presses, -1, sizeof presses);
	int queue[10000], front = 0, back = 0;
	int a = 0, b = 0;
	presses[0] = 0;
	queue[back++] = 0;

	while (front < back) {
		int current = queue[front++];
		for (int i = 0; i < nbuttons; i++) {
			int n = buttons[i].operation(current, buttons[i].arg);
			if (n > 9999 || presses[n] >= 0) continue;
			presses[n] = presses[current] + 1;
			queue[back++] = n;
			if (presses[n] <= 3) a += n;
			b += n;
		}
	}

	printf("A: %d\nB: %d\n", a, b);
	return 0;
}
