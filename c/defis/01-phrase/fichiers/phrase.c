#include <stddef.h>

int main(void)
{
	const int signes[] = {75, 65, 76, 74, 114, 73, 72, 94, 114, 75, 66, 88, 94, 86, 103, 106, 117, 102, 101, 106, 102, 24, 99, 107, 125, 104, 107, 107, 80};
	const size_t taille = sizeof signes / sizeof *signes;
	int cle = 45

	for (size_t i = 0; i < taille; i++)
		putchar(signes[i] ^ clef);
	putchar('\n');
	return 0;
}
