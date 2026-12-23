#include <stdio.h>

enum { NOM = 8, ACCES = 8, FICHE = 12 };

static const unsigned char contenu[] = {61, 55, 58, 60, 4, 63, 62, 40, 4, 61, 52, 46, 40, 32, 23, 1, 12, 2, 25, 15, 104, 99, 9, 1, 22, 11, 24, 13, 38};

int main(int nombre, char **mots)
{
	char fiche[FICHE] = {0};

	if (nombre != 2) {
		puts("Usage : ./serrure NOM, 8 lettres au plus");
		return 2;
	}
	fiche[ACCES] = 'N';
	for (int i = 0; mots[1][i] != '\0' && i < FICHE; i++)
		fiche[i] = mots[1][i];
	printf("Bonjour %.*s. Acces : %c\n", NOM, fiche, fiche[ACCES]);
	if (fiche[ACCES] != 'O')
		return 1;
	for (size_t i = 0; i < sizeof contenu; i++)
		putchar(contenu[i] ^ 91);
	putchar('\n');
	return 0;
}
