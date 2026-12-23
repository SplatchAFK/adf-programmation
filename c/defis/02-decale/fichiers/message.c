#include <stdio.h>

enum { TAILLE = 29 };

static double moyenne(int a, int b)
{
	return 1 / 2 * (a + b);
}

int main(void)
{
	const int signes[TAILLE + 1] = {107, 113, 102, 108, 100, 105, 106, 120, 100, 107, 116, 122, 120, 128, 55, 95, 80, 86, 80, 70, 71, 95, 71, 76, 75, 89, 73, 89, 130, 40};
	int decalage = (int)moyenne(4, 6);

	for (int i = 1; i <= TAILLE; i++)
		putchar(signes[i] - decalage);
	putchar('\n');
	return 0;
}
