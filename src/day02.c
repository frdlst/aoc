#include <stdio.h>
#include <string.h>
#include <stdlib.h> // For qsort

int offset(const char c) {
	switch (c) {
	case 'r': return 0; case 'o': return 1; case 'y': return 2;
	case 'g': return 3; case 'b': return 4; case 'v': return 5;
	default: return -1;
	}
}

int cmp(const void *a, const void *b) {
	int i = (offset(*(const char *)a) + 5) % 6;
	int j = (offset(*(const char *)b) + 5) % 6;
	return j - i;
}

int main(void) {
	//const char* proga = "obbvb";
	//const char* proga = "rybryb";
	//const char* proga = "roygbvroygbvroygbv";
	const char* proga = "ogovovbbvooobbvorgogbgvrovgogvgvrgvggvrgvbrbvvgroooooooovvgrvgvggoboobgggobrvgooogggoogobbvogggobvovoggvgogvrogrogobbboggvogooggogobogvggbvgovoobgvggoooobrrrorovggoorgogggooovooogvbvgrgrgrobovrgvggbbborgvgbvogovvogvvvvogvvrorbgvbvvgbrvrgobvbvvoogvbvvvvrovrggvbvobgovgogovovbbggrrggvvvggggggovgbrgoogbrrgoooorvgvgbgorrogobbobrgvbogovgogrgvgovrovogvovgoorobrovbbgoggvvgorvoorogggooogovrbroogobrovvgggrobrvvoogrvgoogvgoggoobogovvggvvbogbgboooogrogoovogrovgoggogvbovogvooobvggggrobgovrgggovogogggobggbovrobrgovobggvgrvovobgvvbgvrvbvoovogvogobvgrgovogvooggbovobvggvorrgvrgovogrvbgogvvbbrbovrrovgvgbovggrbgrgborgbvovoobovgboogroogrvrgobogrbvoovggoogvoovvovgbovgogobgvvvrbgbgrvgoooovorvvbbrrroobogogvbvgbvooggrgvvggvrvrorbvgvooggrbbrogbovvbgoggovvgobobrbvgvoboggbgogovgoobvvgooooobovoobvgrbgroggorovvgoggogvororvggbrrbbvrvorogoorvrgorbrvrgrgboovvoroorrvrrgogooogvvgbvgogorrggbgogobgboooogrvovbvoooggvvrgobroogovvrgoggvrgoooogroovogrbvgoobggggobgvgovgvovbvgorgobgvrggbgboggooorvvoobobvggbgogorbvvrvovgggrg";
	int n = strlen(proga);
	char progb[n + 1];
	strcpy(progb, proga);
	qsort(progb, n, sizeof(char), cmp);

	int dista = 0, distb = 0;
	for (int i = 0; i < n; i++) {
		dista += 6 - (dista + 6 - offset(proga[i])) % 6;
		distb += 6 - (distb + 6 - offset(progb[i])) % 6;
	}

	printf("A: %d\nB: %d\n", dista, distb);

	return 0;
}
