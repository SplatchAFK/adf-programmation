#include <stdio.h>

int main(void)
{
	int cle[5] = {0, 0, 0, 0, 0};
	int nombre;

	for (int i = 0; scanf("%d", &nombre) == 1; i++)
		putchar(nombre ^ cle[i % 5]);
	putchar('\n');
	return 0;
}
