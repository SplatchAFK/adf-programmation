#include <stdio.h>
#include <stdlib.h>

static const unsigned char contenu[] = {111, 155, 131, 159, 41, 59, 225, 31, 147, 57, 97, 13, 121, 140, 193, 40, 4, 114, 233, 23, 7, 164, 84, 108, 122, 100, 4, 192, 111};

int main(int nombre, char **mots)
{
	if (nombre != 2) {
		puts("Usage : ./coffre CODE, un nombre de 0 à 9999");
		return 2;
	}
	unsigned long code = strtoul(mots[1], NULL, 10) % 10000;
	if ((code * 7919 + 1234) % 65521 != 2405) {
		puts("Mauvais code");
		return 1;
	}
	for (size_t i = 0; i < sizeof contenu; i++) {
		code = (code * 1103 + 4721) % 65536;
		putchar(contenu[i] ^ (int)(code >> 8));
	}
	putchar('\n');
	return 0;
}
