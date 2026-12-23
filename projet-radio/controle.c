#include "controle.h"

enum { MAX_NUMEROS = 1000, MAX_LIGNES = 1500, MAX_BRUT = 1100, MAX_CLAIR = 4000 };

typedef struct {
	const char *famille;
	const char *anglais;
	int paquets[2];
	int trous[2];
	int abimes[2];
	int doublons[2];
	int longueur[2];
	int repetitions;
	int ordre;
} Recette;

typedef struct {
	int numero;
	char *texte;
} Ligne;

static const char *const MOTS[] = {"allo", "ici", "la station", "nord", "le vent", "tourne", "personne", "ne dort", "cap sur", "le phare", "trois heures", "du matin", "la mer", "est calme", "qui parle", "encore", "plus fort", "bien recu", "pas de panique", "Terre en vue"};
static const char SIGNES[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .,!-";

static Ligne lignes[MAX_LIGNES];
static int nb_lignes;
static char *clairs[MAX_NUMEROS];

static char *copier(const char *texte)
{
	char *copie = malloc(strlen(texte) + 1);
	if (!copie)
		arreter("malloc");
	return strcpy(copie, texte);
}

static int somme(const char *contenu)
{
	int total = 0;
	for (; *contenu; contenu++)
		total += (unsigned char)*contenu;
	return total % atoi(variante("modulo"));
}

static void fabriquer(char brut[MAX_BRUT], char clair[MAX_CLAIR], int longueur, int repetitions)
{
	size_t b = 0;
	size_t c = 0;
	while ((int)b < longueur) {
		char signe = SIGNES[hasard(0, (int)sizeof SIGNES - 2)];
		int reste = longueur - (int)b;
		const char *mot = MOTS[hasard(0, (int)(sizeof MOTS / sizeof *MOTS) - 1)];
		if (reste >= 3 && hasard(1, 100) <= repetitions) {
			int fois = hasard(2, 9);
			b += (size_t)sprintf(brut + b, "%s%d%c", variante("repetition"), fois, signe);
			while (fois--)
				clair[c++] = signe;
		} else if (reste > (int)strlen(mot) && hasard(0, 2)) {
			b += (size_t)sprintf(brut + b, "%s ", mot);
			c += (size_t)sprintf(clair + c, "%s ", mot);
		} else {
			brut[b++] = signe;
			clair[c++] = signe;
		}
	}
	brut[b] = '\0';
	clair[c] = '\0';
}

static void poser(int place, int numero, const char *texte)
{
	if (nb_lignes == MAX_LIGNES)
		arreter("trop de lignes");
	memmove(lignes + place + 1, lignes + place, sizeof *lignes * (size_t)(nb_lignes - place));
	lignes[place] = (Ligne){numero, copier(texte)};
	nb_lignes++;
}

static void ecrire_paquet(char *ligne, int numero, const char *contenu)
{
	sprintf(ligne, "%d%s%s%s%d", numero, variante("separateur"), contenu, variante("separateur"), somme(contenu));
}

static void abimer(char *ligne, int numero)
{
	char brut[MAX_BRUT];
	char clair[MAX_CLAIR];
	const char *s = variante("separateur");
	int modulo = atoi(variante("modulo"));
	fabriquer(brut, clair, hasard(1, 20), 10);
	int bonne = somme(brut);
	switch (hasard(0, 9)) {
	case 0: sprintf(ligne, "%d%s%s", numero, s, brut); break;
	case 1: sprintf(ligne, "%d%s%s%s%d%s", numero, s, brut, s, bonne, s); break;
	case 2: sprintf(ligne, "%dx%s%s%s%d", numero, s, brut, s, bonne); break;
	case 3: sprintf(ligne, "%s%s%s%d", s, brut, s, bonne); break;
	case 4: sprintf(ligne, "-%d%s%s%s%d", numero, s, brut, s, bonne); break;
	case 5: sprintf(ligne, "%d%s%s%s", numero, s, brut, s); break;
	case 6: sprintf(ligne, "%d%s%s%s%d", hasard(1000, 99999), s, brut, s, bonne); break;
	case 7: *ligne = '\0'; break;
	default: sprintf(ligne, "%d%s%s%s%d", numero, s, brut, s, (bonne + hasard(1, modulo - 1)) % modulo);
	}
}

static int entre(const int bornes[2])
{
	return hasard(bornes[0], bornes[1]);
}

static void vider(void)
{
	for (int i = 0; i < nb_lignes; i++)
		free(lignes[i].texte);
	nb_lignes = 0;
	for (int i = 0; i < MAX_NUMEROS; i++) {
		free(clairs[i]);
		clairs[i] = NULL;
	}
}

static void ecrire_cas(const char *famille, int dernier, int coupe)
{
	nouveau_cas(famille);
	for (int i = 0; i < nb_lignes; i++)
		donner("%s%s", lignes[i].texte, i + 1 == nb_lignes && coupe ? "" : "\n");
	for (int i = 0; i <= dernier; i++)
		attendre("%s", clairs[i] ? clairs[i] : variante("trou"));
	if (dernier < 0) {
		attendre("silence");
		attendre_code(1);
	}
	attendre("\n");
	vider();
}

static void emission(const Recette *r)
{
	char brut[MAX_BRUT];
	char clair[MAX_CLAIR];
	char ligne[MAX_BRUT + 64];
	int paquets = entre(r->paquets);
	int trous = paquets ? entre(r->trous) : 0;
	int dernier = paquets + trous - 1;
	int doublons = paquets ? entre(r->doublons) : 0;
	int abimes = entre(r->abimes);
	char absent[MAX_NUMEROS] = "";
	while (trous) {
		int place = hasard(0, dernier - 1);
		trous -= !absent[place];
		absent[place] = 1;
	}
	for (int i = 0; i <= dernier; i++) {
		if (absent[i])
			continue;
		fabriquer(brut, clair, entre(r->longueur), r->repetitions);
		clairs[i] = copier(clair);
		ecrire_paquet(ligne, i, brut);
		poser(r->ordre ? nb_lignes : hasard(0, nb_lignes), i, ligne);
	}
	while (doublons--) {
		int place = hasard(0, nb_lignes - 1);
		int numero = lignes[place].numero;
		if (hasard(0, 3)) {
			fabriquer(brut, clair, entre(r->longueur), r->repetitions);
			ecrire_paquet(ligne, numero, brut);
		} else
			strcpy(ligne, lignes[place].texte);
		poser(hasard(place + 1, nb_lignes), numero, ligne);
	}
	while (abimes--) {
		abimer(ligne, hasard(0, dernier < 0 ? 9 : dernier + 2));
		poser(hasard(0, nb_lignes), -1, ligne);
	}
	ecrire_cas(dire(r->famille, r->anglais), dernier, nb_lignes && *lignes[nb_lignes - 1].texte && !hasard(0, 4));
}

static void exemples(void)
{
	char brut[MAX_BRUT];
	char ligne[MAX_BRUT + 64];
	const char *s = variante("separateur");
	const char *fin = " ici le phare";
	const Recette melange = {"exemple", "exemple", {4, 6}, {1, 1}, {1, 2}, {1, 1}, {4, 14}, 15, 0};
	const Recette muet = {"exemple", "exemple", {0, 0}, {0, 0}, {3, 3}, {0, 0}, {4, 14}, 0, 0};
	ecrire_paquet(ligne, 2, fin);
	poser(0, 2, ligne);
	sprintf(brut, "tu m'entends");
	sprintf(ligne, "1%s%s%s%d", s, brut, s, (somme(brut) + 5) % atoi(variante("modulo")));
	poser(1, -1, ligne);
	sprintf(brut, "All%s4o ", variante("repetition"));
	ecrire_paquet(ligne, 0, brut);
	poser(2, 0, ligne);
	clairs[0] = copier("Alloooo ");
	clairs[2] = copier(fin);
	ecrire_cas("exemple", 2, 0);
	emission(&melange);
	emission(&muet);
}

int main(int nombre, char **mots)
{
	static const Recette recettes[] = {
		{"un seul paquet", "a single packet", {1, 1}, {0, 0}, {0, 0}, {0, 0}, {1, 40}, 0, 1},
		{"dans le désordre", "out of order", {2, 30}, {0, 0}, {0, 0}, {0, 0}, {1, 30}, 0, 0},
		{"des répétitions", "repetitions", {1, 8}, {0, 0}, {0, 0}, {0, 0}, {3, 40}, 45, 1},
		{"des paquets abîmés", "damaged packets", {1, 12}, {0, 0}, {1, 10}, {0, 0}, {1, 30}, 0, 1},
		{"des doublons", "duplicates", {1, 12}, {0, 0}, {0, 0}, {1, 8}, {1, 30}, 0, 0},
		{"des trous", "gaps", {1, 12}, {1, 6}, {0, 0}, {0, 0}, {1, 30}, 0, 0},
		{"des contenus vides", "empty contents", {2, 12}, {0, 2}, {0, 0}, {0, 0}, {0, 2}, 0, 0},
		{"rien de valable", "nothing valid", {0, 0}, {0, 0}, {0, 8}, {0, 0}, {1, 20}, 0, 0},
		{"des lignes longues", "long lines", {1, 3}, {0, 1}, {0, 1}, {0, 1}, {300, 1000}, 2, 0},
		{"tout mélangé", "everything mixed", {5, 200}, {1, 20}, {1, 30}, {1, 20}, {0, 25}, 10, 0}
	};
	if (!commencer(nombre, mots))
		exemples();
	for (int i = 0; encore(); i++)
		emission(&recettes[i % (int)(sizeof recettes / sizeof *recettes)]);
	return terminer();
}
