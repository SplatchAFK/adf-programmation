#include "controle.h"

enum { MAX_NOTES = 400, MAX_TEXTE = 400, MAX_GESTES = 900, MAX_ETIQUETTES = 64 };

typedef enum { NOTER, JOUR, CHERCHER, EFFACER, ETIQUETTES, RESUME, ANNULER, NB_GESTES } Geste;

typedef struct {
	const char *famille;
	const char *family;
	int longueur[2];
	int mots;
	int erreurs;
	int poids[NB_GESTES];
} Recette;

typedef struct {
	int numero;
	int la;
	int points;
	char date[11];
	char texte[MAX_TEXTE];
} Note;

static const char *const MOTS[] = {"vu", "un", "phare", "au", "loin", "repare", "la", "radio", "Terre", "calme", "vent", "du", "nord", "pluie", "carte", "perdue", "moteur", "chaud", "Banana", "ananas", "soupe", "encore", "bonne", "nuit", "Lune", "ronde", "corde", "cordage", "port", "porte", "oiseau", "trois", "baleines"};
static const char *const NOMS[] = {"mer", "bord", "radio", "Mer", "meteo", "repas", "idee", "Bord", "cap", "nuit"};
static const int JOURS[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

static Note notes[MAX_NOTES];
static int nb_notes;
static int pile[MAX_GESTES];
static int hauteur;
static char aujourdhui[11];

static int bissextile(int annee)
{
	return (annee % 4 == 0 && annee % 100 != 0) || annee % 400 == 0;
}

static int dernier_jour(int annee, int mois)
{
	return JOURS[mois - 1] + (mois == 2 && bissextile(annee));
}

static char petit(char c)
{
	return c >= 'A' && c <= 'Z' ? (char)(c - 'A' + 'a') : c;
}

static void en_petit(char *sortie, const char *texte)
{
	while ((*sortie++ = petit(*texte)) != '\0')
		texte++;
}

static int compter(const char *texte, const char *mot)
{
	int total = 0;
	size_t taille = strlen(mot);
	for (const char *c = strstr(texte, mot); c; c = strstr(c + taille, mot))
		total++;
	return total;
}

static void une_phrase(char *texte, int mots)
{
	size_t n = 0;
	int nombre = hasard(1, mots);
	for (int i = 0; i < nombre; i++) {
		if (i)
			texte[n++] = ' ';
		if (hasard(0, 3) == 0)
			n += (size_t)sprintf(texte + n, "%s%s", variante("marque"), hasard(0, 24) ? NOMS[hasard(0, 9)] : "");
		else
			n += (size_t)sprintf(texte + n, "%s", MOTS[hasard(0, (int)(sizeof MOTS / sizeof *MOTS) - 1)]);
	}
	texte[n] = '\0';
}

static void noter(const char *texte)
{
	if (!*texte) {
		donner("noter\n");
		attendre("rien a noter\n");
		return;
	}
	Note *n = &notes[nb_notes];
	n->numero = atoi(variante("premier")) + nb_notes;
	n->la = 1;
	strcpy(n->date, aujourdhui);
	strcpy(n->texte, texte);
	pile[hauteur++] = nb_notes++;
	donner("noter %s\n", texte);
	attendre("note %d\n", n->numero);
}

static void changer_jour(int annee, int mois, int jour)
{
	char date[40];
	int bon = mois >= 1 && mois <= 12 && jour >= 1 && jour <= dernier_jour(annee, mois);
	snprintf(date, sizeof date, "%04d-%02d-%02d", annee, mois, jour);
	donner("jour %s\n", date);
	if (bon)
		snprintf(aujourdhui, sizeof aujourdhui, "%.10s", date);
	else
		attendre("date impossible\n");
}

static int avant(const Note *a, const Note *b)
{
	if (a->points != b->points)
		return a->points > b->points;
	int dates = strcmp(a->date, b->date);
	return dates ? dates > 0 : a->numero > b->numero;
}

static void chercher(const char *mots)
{
	const Note *trouvees[MAX_NOTES];
	char texte[MAX_TEXTE];
	char demande[MAX_TEXTE];
	int nombre = 0;
	int maximum = atoi(variante("maximum"));
	donner("chercher %s\n", mots);
	for (int i = 0; i < nb_notes; i++) {
		int tous = notes[i].la;
		en_petit(texte, notes[i].texte);
		en_petit(demande, mots);
		notes[i].points = 0;
		for (char *m = strtok(demande, " "); m; m = strtok(NULL, " ")) {
			int fois = compter(texte, m);
			tous &= fois > 0;
			notes[i].points += fois;
		}
		if (!tous)
			continue;
		int k = nombre++;
		for (; k > 0 && avant(&notes[i], trouvees[k - 1]); k--)
			trouvees[k] = trouvees[k - 1];
		trouvees[k] = &notes[i];
	}
	if (!nombre)
		attendre("rien trouve\n");
	for (int i = 0; i < nombre && i < maximum; i++)
		attendre("%d %s %s %s %s\n", trouvees[i]->numero, variante("barre"), trouvees[i]->date, variante("barre"), trouvees[i]->texte);
	if (nombre > maximum)
		attendre("encore %d\n", nombre - maximum);
}

static void effacer(int numero)
{
	int rang = numero - atoi(variante("premier"));
	int bon = rang >= 0 && rang < nb_notes && notes[rang].la;
	donner("effacer %d\n", numero);
	attendre(bon ? "effacee %d\n" : "inconnue %d\n", numero);
	if (bon) {
		notes[rang].la = 0;
		pile[hauteur++] = rang;
	}
}

static void annuler(void)
{
	donner("annuler\n");
	attendre(hauteur ? "annule\n" : "rien a annuler\n");
	if (hauteur) {
		int rang = pile[--hauteur];
		notes[rang].la = !notes[rang].la;
	}
}

static void ranger_etiquettes(void)
{
	char noms[MAX_ETIQUETTES][24];
	int fois[MAX_ETIQUETTES];
	int nombre = 0;
	char marque = *variante("marque");
	donner("etiquettes\n");
	for (int i = 0; i < nb_notes; i++) {
		char texte[MAX_TEXTE];
		int vues[MAX_ETIQUETTES] = {0};
		en_petit(texte, notes[i].texte);
		for (char *m = notes[i].la ? strtok(texte, " ") : NULL; m; m = strtok(NULL, " ")) {
			int k = 0;
			if (*m != marque || !m[1])
				continue;
			while (k < nombre && strcmp(noms[k], m) != 0)
				k++;
			if (k == nombre) {
				strcpy(noms[nombre], m);
				fois[nombre++] = 0;
			}
			fois[k] += !vues[k];
			vues[k] = 1;
		}
	}
	if (!nombre)
		attendre("aucune etiquette\n");
	for (int reste = nombre; reste > 0; reste--) {
		int mieux = -1;
		for (int k = 0; k < nombre; k++)
			if (fois[k] && (mieux < 0 || fois[k] > fois[mieux] || (fois[k] == fois[mieux] && strcmp(noms[k], noms[mieux]) < 0)))
				mieux = k;
		attendre("%s %d\n", noms[mieux], fois[mieux]);
		fois[mieux] = 0;
	}
}

static void resumer(void)
{
	char avant_lui[8] = "";
	donner("resume\n");
	for (;;) {
		const char *mois = NULL;
		int nombre = 0;
		for (int i = 0; i < nb_notes; i++)
			if (notes[i].la && strncmp(notes[i].date, avant_lui, 7) > 0 && (!mois || strncmp(notes[i].date, mois, 7) < 0))
				mois = notes[i].date;
		for (int i = 0; mois && i < nb_notes; i++)
			nombre += notes[i].la && strncmp(notes[i].date, mois, 7) == 0;
		if (!mois)
			break;
		attendre("%.7s %d\n", mois, nombre);
		snprintf(avant_lui, sizeof avant_lui, "%.7s", mois);
	}
	if (!*avant_lui)
		attendre("carnet vide\n");
}

static void une_recherche(int rate)
{
	char mots[MAX_TEXTE];
	char bout[24];
	size_t n = 0;
	int nombre = hasard(1, 3) == 1 ? 2 : 1;
	for (int i = 0; i < nombre; i++) {
		const char *mot = MOTS[hasard(0, (int)(sizeof MOTS / sizeof *MOTS) - 1)];
		int taille = (int)strlen(mot);
		snprintf(bout, sizeof bout, "%.*s", hasard(0, 2) || taille < 4 ? taille : hasard(2, 3), mot);
		if (hasard(0, 5) == 0)
			snprintf(bout, sizeof bout, "%s%s", variante("marque"), NOMS[hasard(0, 9)]);
		if (hasard(0, 7) == 0)
			strcpy(bout, "ana");
		n += (size_t)sprintf(mots + n, "%s%s", i ? " " : "", rate ? "sirene" : bout);
	}
	chercher(mots);
}

static void un_jour(int rate)
{
	int annee = hasard(0, 5) ? 2026 : hasard(0, 1) ? 2028 : 2100;
	int mois = hasard(0, 3) ? hasard(1, 12) : 2;
	int jour = hasard(0, 3) ? hasard(1, dernier_jour(annee, mois)) : dernier_jour(annee, mois);
	if (rate && hasard(0, 1))
		mois = hasard(0, 1) ? 0 : 13;
	else if (rate)
		jour = dernier_jour(annee, mois) + 1;
	changer_jour(annee, mois, jour);
}

static void inconnue(void)
{
	static const char *const autres[] = {"ouvrir", "Noter", "chercher-tout", "aide", "fin"};
	const char *mot = autres[hasard(0, 4)];
	donner("%s%s\n", mot, hasard(0, 1) ? " tout de suite" : "");
	attendre("je ne comprends pas %s\n", mot);
}

static void faire(Geste g, const Recette *r)
{
	char texte[MAX_TEXTE];
	int rate = hasard(1, 100) <= r->erreurs;
	if (rate && hasard(0, 3) == 0) {
		if (hasard(0, 1))
			donner("\n");
		else
			inconnue();
		return;
	}
	switch (g) {
	case NOTER:
		une_phrase(texte, r->mots);
		noter(rate ? "" : texte);
		break;
	case JOUR: un_jour(rate); break;
	case CHERCHER: une_recherche(rate); break;
	case EFFACER: effacer(atoi(variante("premier")) + (rate || !nb_notes ? nb_notes + hasard(0, 9) : hasard(0, nb_notes - 1))); break;
	case ETIQUETTES: ranger_etiquettes(); break;
	case RESUME: resumer(); break;
	default: annuler();
	}
}

static void neuf(void)
{
	nb_notes = hauteur = 0;
	strcpy(aujourdhui, "2026-01-01");
}

static void ecrire_cas(const Recette *r)
{
	int total = 0;
	nouveau_cas(dire(r->famille, r->family));
	neuf();
	for (int i = 0; i < NB_GESTES; i++)
		total += r->poids[i];
	for (int reste = hasard(r->longueur[0], r->longueur[1]); reste > 0; reste--) {
		int n = hasard(1, total);
		int g = 0;
		while (n > r->poids[g])
			n -= r->poids[g++];
		faire((Geste)g, r);
	}
}

static void premier_exemple(void)
{
	char texte[MAX_TEXTE];
	const char *m = variante("marque");
	nouveau_cas("exemple");
	neuf();
	changer_jour(2026, 3, 14);
	snprintf(texte, sizeof texte, "vu un phare au loin %smer", m);
	noter(texte);
	snprintf(texte, sizeof texte, "repare la radio %sbord %sradio", m, m);
	noter(texte);
	changer_jour(2026, 4, 2);
	snprintf(texte, sizeof texte, "la radio du Phare repond %sradio", m);
	noter(texte);
	chercher("phare");
	chercher("radio");
	ranger_etiquettes();
	resumer();
	effacer(atoi(variante("premier")));
	annuler();
	changer_jour(2026, 2, 30);
}

int main(int nombre, char **mots)
{
	static const Recette RECETTES[] = {
		{"écrire des notes", "writing notes", {1, 12}, 8, 0, {[NOTER] = 6, [JOUR] = 1}},
		{"changer de jour", "changing the date", {2, 16}, 6, 25, {[NOTER] = 3, [JOUR] = 5, [RESUME] = 1}},
		{"chercher un mot", "searching a word", {4, 24}, 9, 0, {[NOTER] = 6, [CHERCHER] = 4}},
		{"ranger les réponses", "ordering the answers", {20, 60}, 12, 0, {[NOTER] = 7, [JOUR] = 2, [CHERCHER] = 4}},
		{"effacer", "erasing", {5, 26}, 7, 15, {[NOTER] = 6, [EFFACER] = 4, [CHERCHER] = 2}},
		{"les étiquettes", "tags", {4, 26}, 8, 0, {[NOTER] = 7, [ETIQUETTES] = 2, [EFFACER] = 1}},
		{"le résumé par mois", "the summary by month", {5, 30}, 5, 0, {[NOTER] = 5, [JOUR] = 5, [RESUME] = 2, [EFFACER] = 1}},
		{"annuler", "undoing", {5, 30}, 6, 0, {[NOTER] = 6, [EFFACER] = 3, [ANNULER] = 6, [CHERCHER] = 2, [RESUME] = 1}},
		{"des erreurs", "errors", {5, 24}, 6, 55, {[NOTER] = 4, [JOUR] = 2, [CHERCHER] = 2, [EFFACER] = 3, [ANNULER] = 3, [ETIQUETTES] = 1, [RESUME] = 1}},
		{"un an de bord", "a year on board", {140, 270}, 14, 4, {[NOTER] = 20, [JOUR] = 6, [CHERCHER] = 5, [EFFACER] = 3, [ANNULER] = 3, [ETIQUETTES] = 1, [RESUME] = 1}}};
	if (!commencer(nombre, mots)) {
		premier_exemple();
		ecrire_cas(&RECETTES[3]);
		ecrire_cas(&RECETTES[7]);
		ecrire_cas(&RECETTES[8]);
	}
	for (int i = 0; encore(); i++)
		ecrire_cas(&RECETTES[i % 10]);
	return terminer();
}
