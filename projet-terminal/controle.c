#include "controle.h"

enum { MAX_NOEUDS = 160, MAX_NOM = 40, MAX_LONG = 900, MAX_FICHIER = 700, PROFONDEUR = 6 };

typedef struct {
	char nom[MAX_NOM];
	int parent;
	int dossier;
	int vivant;
	char texte[MAX_FICHIER];
} Noeud;

typedef enum { PWD, CD, CD_SEUL, LS, MKDIR, ECHO, VERS_FICHIER, CAT, CAT_VERS, RM, MV, FIND, INCONNUE, VIDE, NB_COMMANDES } Commande;

typedef struct {
	const char *famille;
	const char *family;
	int longueur[2];
	int guillemets;
	int perdus;
	int poids[NB_COMMANDES];
} Recette;

static const char *const NOMS[] = {"photos", "notes", "plan", "Mes notes", "carte.txt", "liste.txt", "a", "b.c", "nuit > jour", "vieux phare", "ete 2026", "TODO", "radio", "code", "Projets", "sans fin", "x1", "phare.txt"};
static const char *const MOTS[] = {"le", "phare", "de", "nuit", "vent", "l'ile", "un \"cap\"", "3 > 2", "a  b", "ok", "`date`", "radio", "nord", "...", "mer", "$HOME", "cd ..", "*"};

static Noeud noeuds[MAX_NOEUDS];
static int nb_noeuds;
static int ici;
static int maison;
static int rate;
static int guillemets;
static int perdus;

static int creer(int parent, const char *nom, int dossier)
{
	if (nb_noeuds == MAX_NOEUDS)
		arreter("trop de noeuds");
	noeuds[nb_noeuds] = (Noeud){"", parent, dossier, 1, ""};
	snprintf(noeuds[nb_noeuds].nom, MAX_NOM, "%s", nom);
	return nb_noeuds++;
}

static int trouver(int parent, const char *nom)
{
	for (int i = 1; i < nb_noeuds; i++)
		if (noeuds[i].vivant && noeuds[i].parent == parent && strcmp(noeuds[i].nom, nom) == 0)
			return i;
	return -1;
}

static int contient(int haut, int bas)
{
	while (bas != haut && bas != 0)
		bas = noeuds[bas].parent;
	return bas == haut;
}

static int profondeur(int n)
{
	int p = 0;
	for (; n; n = noeuds[n].parent)
		p++;
	return p;
}

static void chemin_entier(int n, char *chemin)
{
	int suite[MAX_NOEUDS];
	int nombre = 0;
	size_t ecrit = 0;
	for (; n; n = noeuds[n].parent)
		suite[nombre++] = n;
	strcpy(chemin, "/");
	while (nombre)
		ecrit += (size_t)sprintf(chemin + ecrit, "/%s", noeuds[suite[--nombre]].nom);
}

static void detour(char *chemin)
{
	char copie[MAX_LONG];
	char *barre = strchr(chemin, '/');
	snprintf(copie, sizeof copie, "%s", chemin);
	if (barre && hasard(0, 1))
		sprintf(chemin + (barre - chemin), "%s%s", hasard(0, 1) ? "/./" : "//", copie + (barre - chemin) + 1);
	else if (*chemin != '/')
		sprintf(chemin, "./%s", copie);
}

static void chemin_vers(int n, char *chemin)
{
	int suite[MAX_NOEUDS];
	int nombre = 0;
	int commun = ici;
	size_t ecrit = 0;
	int nomme = n && !contient(n, ici);
	*chemin = '\0';
	if (hasard(0, 3) == 0) {
		chemin_entier(n, chemin);
	} else {
		for (; !contient(commun, n); commun = noeuds[commun].parent)
			ecrit += (size_t)sprintf(chemin + ecrit, "%s..", ecrit ? "/" : "");
		for (; n != commun; n = noeuds[n].parent)
			suite[nombre++] = n;
		while (nombre) {
			ecrit += (size_t)sprintf(chemin + ecrit, "%s%s", ecrit ? "/" : "", noeuds[suite[--nombre]].nom);
		}
		if (!ecrit)
			strcpy(chemin, ".");
	}
	if (nomme && hasard(0, 5) == 0)
		detour(chemin);
}

static void chemin_nomme(int n, char *chemin)
{
	if (contient(n, ici))
		chemin_entier(n, chemin);
	else
		chemin_vers(n, chemin);
}

static void chemin_dans(int parent, const char *nom, char *chemin)
{
	chemin_vers(parent, chemin);
	if (strcmp(chemin, ".") == 0)
		snprintf(chemin, MAX_LONG, "%s", nom);
	else
		sprintf(chemin + strlen(chemin), "%s%s", chemin[strlen(chemin) - 1] == '/' ? "" : "/", nom);
}

static int au_hasard(int dossier)
{
	int nombre = 0;
	int choisi = -1;
	for (int i = 0; i < nb_noeuds; i++)
		if (noeuds[i].vivant && (dossier < 0 || noeuds[i].dossier == dossier) && hasard(0, nombre++) == 0)
			choisi = i;
	return choisi;
}

static const char *nom_libre(int parent)
{
	for (int i = 0; i < 30; i++) {
		const char *nom = NOMS[hasard(0, (int)(sizeof NOMS / sizeof *NOMS) - 1)];
		if (trouver(parent, nom) < 0)
			return nom;
	}
	return NULL;
}

static void chemin_perdu(char *chemin, int nouveau)
{
	int fichier = au_hasard(0);
	if (fichier >= 0 && hasard(0, 2) == 0)
		chemin_dans(fichier, "suite", chemin);
	else
		chemin_dans(au_hasard(1), !nouveau && hasard(0, 1) ? "nulle part" : "perdu/ailleurs", chemin);
}

static void ecrire_mot(const char *mot)
{
	const char *g = variante("guillemet");
	int taille = (int)strlen(mot);
	int debut = 0;
	int fin = taille;
	int force = !taille || strpbrk(mot, " >") != NULL;
	donner(" ");
	if (!force && hasard(1, 100) > guillemets) {
		donner("%s", mot);
		return;
	}
	if (hasard(0, 1) && taille) {
		if (force) {
			debut = hasard(0, (int)strcspn(mot, " >"));
			fin = taille - hasard(0, (int)strlen(mot) - 1 - (int)(strrchr(mot, '>') && (!strrchr(mot, ' ') || strrchr(mot, '>') > strrchr(mot, ' ')) ? strrchr(mot, '>') - mot : strrchr(mot, ' ') - mot));
		} else {
			debut = hasard(0, taille);
			fin = hasard(debut, taille);
		}
	}
	donner("%.*s%s%.*s%s%s", debut, mot, g, fin - debut, mot + debut, g, mot + fin);
}

static void rater(const char *raison, const char *mot)
{
	attendre("%s : %s : %s\n", variante("erreur"), raison, mot);
	rate = 1;
}

static int comparer(const void *a, const void *b)
{
	return strcmp(*(char *const *)a, *(char *const *)b);
}

static void lister(int dossier)
{
	const char *noms[MAX_NOEUDS];
	int nombre = 0;
	for (int i = 1; i < nb_noeuds; i++)
		if (noeuds[i].vivant && noeuds[i].parent == dossier)
			noms[nombre++] = noeuds[i].nom;
	qsort(noms, (size_t)nombre, sizeof *noms, comparer);
	for (int i = 0; i < nombre; i++)
		attendre("%s%s\n", noms[i], noeuds[trouver(dossier, noms[i])].dossier ? variante("marque") : "");
}

static void chercher(const char *mot)
{
	static char chemins[MAX_NOEUDS][MAX_LONG];
	const char *tries[MAX_NOEUDS];
	int nombre = 0;
	for (int i = 1; i < nb_noeuds; i++)
		if (noeuds[i].vivant && i != ici && contient(ici, i) && strstr(noeuds[i].nom, mot)) {
			chemin_entier(i, chemins[nombre]);
			tries[nombre] = chemins[nombre];
			nombre++;
		}
	qsort(tries, (size_t)nombre, sizeof *tries, comparer);
	for (int i = 0; i < nombre; i++)
		attendre("%s\n", tries[i]);
}

static void deposer(const char *texte)
{
	char chemin[MAX_LONG];
	int ajoute = hasard(0, 2) == 0;
	int cible = au_hasard(0);
	int parent = 0;
	const char *nom = NULL;
	int perdu = hasard(1, 100) <= perdus;
	if (cible < 0 || hasard(0, 1)) {
		parent = hasard(0, 1) ? ici : au_hasard(1);
		nom = nom_libre(parent);
	}
	if (perdu && hasard(0, 1)) {
		cible = hasard(1, nb_noeuds - 1);
		if (!noeuds[cible].vivant || !noeuds[cible].dossier)
			cible = maison;
		nom = NULL;
	} else if (perdu)
		cible = -1;
	else if (nom)
		cible = creer(parent, nom, 0);
	if (cible < 0)
		chemin_perdu(chemin, 1);
	else
		chemin_nomme(cible, chemin);
	donner("%s%s%s", hasard(0, 3) ? " " : "", ajoute ? ">>" : ">", hasard(0, 3) ? "" : " ");
	ecrire_mot(chemin);
	donner("\n");
	if (cible < 0)
		rater("introuvable", chemin);
	else if (noeuds[cible].dossier)
		rater("pas un fichier", chemin);
	else {
		char ancien[MAX_FICHIER] = "";
		if (ajoute)
			strcpy(ancien, noeuds[cible].texte);
		char neuf[MAX_FICHIER * 2 + 1];
		snprintf(neuf, sizeof neuf, "%s%s", ancien, texte);
		if (strlen(neuf) >= MAX_FICHIER)
			arreter("fichier trop long");
		strcpy(noeuds[cible].texte, neuf);
	}
}

static int tient(const char *texte)
{
	size_t plus_long = 0;
	for (int i = 0; i < nb_noeuds; i++)
		if (noeuds[i].vivant && strlen(noeuds[i].texte) > plus_long)
			plus_long = strlen(noeuds[i].texte);
	return plus_long + strlen(texte) < MAX_FICHIER - 1;
}

static void dire_echo(int fichier)
{
	char texte[300] = "";
	const char *mots[8];
	int nombre = hasard(fichier ? 1 : 0, 6);
	for (int i = 0; i < nombre; i++) {
		do
			mots[i] = hasard(0, 14) ? MOTS[hasard(0, (int)(sizeof MOTS / sizeof *MOTS) - 1)] : "";
		while (strstr(mots[i], variante("guillemet")));
		sprintf(texte + strlen(texte), "%s%s", i ? " " : "", mots[i]);
	}
	strcat(texte, "\n");
	fichier = fichier && tient(texte);
	donner("%secho", hasard(0, 12) ? "" : "  ");
	for (int i = 0; i < nombre; i++) {
		donner("%s", hasard(0, 6) ? "" : "  ");
		ecrire_mot(mots[i]);
	}
	if (fichier)
		deposer(texte);
	else {
		donner("\n");
		attendre("%s", texte);
	}
}

static void lire(int vers)
{
	char chemin[MAX_LONG];
	int n = hasard(1, 100) <= perdus ? hasard(0, 1) ? -1 : au_hasard(1) : au_hasard(0);
	if (n < 0)
		chemin_perdu(chemin, 0);
	else
		chemin_vers(n, chemin);
	donner("cat");
	ecrire_mot(chemin);
	if (n >= 0 && !noeuds[n].dossier && vers && tient(noeuds[n].texte)) {
		char texte[MAX_FICHIER];
		strcpy(texte, noeuds[n].texte);
		deposer(texte);
		return;
	}
	if (vers && (n < 0 || noeuds[n].dossier)) {
		donner(" >");
		ecrire_mot(hasard(0, 1) ? "copie" : "rien/copie");
	}
	donner("\n");
	if (n < 0)
		rater("introuvable", chemin);
	else if (noeuds[n].dossier)
		rater("pas un fichier", chemin);
	else
		attendre("%s", noeuds[n].texte);
}

static void aller(int lister_seulement)
{
	char chemin[MAX_LONG];
	int n = hasard(1, 100) <= perdus ? hasard(0, 1) ? -1 : au_hasard(0) : au_hasard(1);
	if (lister_seulement && hasard(0, 1)) {
		donner("ls\n");
		lister(ici);
		return;
	}
	if (n < 0)
		chemin_perdu(chemin, 0);
	else
		chemin_vers(n, chemin);
	donner(lister_seulement ? "ls" : "cd");
	ecrire_mot(chemin);
	donner("\n");
	if (n < 0)
		rater("introuvable", chemin);
	else if (!noeuds[n].dossier)
		rater("pas un dossier", chemin);
	else if (lister_seulement)
		lister(n);
	else
		ici = n;
}

static void fabriquer(void)
{
	char chemin[MAX_LONG];
	int parent = hasard(0, 2) ? ici : au_hasard(1);
	const char *nom = nom_libre(parent);
	int perdu = hasard(1, 100) <= perdus;
	int n = perdu && hasard(0, 1) ? hasard(1, nb_noeuds - 1) : -1;
	if (!nom || profondeur(parent) >= PROFONDEUR) {
		parent = 0;
		nom = nom_libre(0);
	}
	if (n >= 0 && !noeuds[n].vivant)
		n = maison;
	if (n >= 0)
		chemin_nomme(n, chemin);
	else if (perdu || !nom)
		chemin_perdu(chemin, 1);
	else
		chemin_dans(parent, nom, chemin);
	donner("mkdir");
	ecrire_mot(chemin);
	donner("\n");
	if (n >= 0)
		rater("existe deja", chemin);
	else if (perdu || !nom)
		rater("introuvable", chemin);
	else
		creer(parent, nom, 1);
}

static int plein(int n)
{
	for (int i = 1; i < nb_noeuds; i++)
		if (noeuds[i].vivant && noeuds[i].parent == n)
			return 1;
	return 0;
}

static void supprimer(void)
{
	char chemin[MAX_LONG];
	int n = hasard(1, 100) <= perdus ? hasard(-1, nb_noeuds - 1) : au_hasard(hasard(0, 3) == 0);
	if (n == 0 || (n > 0 && !noeuds[n].vivant))
		n = ici ? ici : maison;
	if (n == maison && !contient(n, ici))
		n = -1;
	if (n < 0)
		chemin_perdu(chemin, 0);
	else
		chemin_nomme(n, chemin);
	donner("rm");
	ecrire_mot(chemin);
	donner("\n");
	if (n < 0)
		rater("introuvable", chemin);
	else if (contient(n, ici))
		rater("interdit", chemin);
	else if (plein(n))
		rater("pas vide", chemin);
	else
		noeuds[n].vivant = 0;
}

static void deplacer(void)
{
	char depart[MAX_LONG];
	char arrivee[MAX_LONG];
	int a = hasard(1, 100) <= perdus && hasard(0, 1) ? -1 : au_hasard(-1);
	int b = hasard(0, 1) ? au_hasard(-1) : -1;
	int parent = au_hasard(1);
	const char *nom = nom_libre(parent);
	int perdu = !nom || (b < 0 && hasard(1, 100) <= perdus);
	if (a == 0)
		a = maison;
	if (a == maison && !contient(a, ici))
		a = -1;
	if (b == 0)
		b = maison;
	if (a < 0)
		chemin_perdu(depart, 0);
	else
		chemin_nomme(a, depart);
	if (b >= 0)
		chemin_nomme(b, arrivee);
	else if (perdu)
		chemin_perdu(arrivee, 1);
	else
		chemin_dans(parent, nom, arrivee);
	donner("mv");
	ecrire_mot(depart);
	ecrire_mot(arrivee);
	donner("\n");
	if (a < 0) {
		rater("introuvable", depart);
		return;
	}
	if (contient(a, ici)) {
		rater("interdit", depart);
		return;
	}
	if (b < 0 && perdu) {
		rater("introuvable", arrivee);
		return;
	}
	if (b >= 0) {
		int dedans = noeuds[b].dossier;
		parent = dedans ? b : noeuds[b].parent;
		nom = dedans ? noeuds[a].nom : noeuds[b].nom;
	}
	int prise = trouver(parent, nom);
	if (contient(a, parent) || prise == a)
		rater("interdit", arrivee);
	else if (prise >= 0)
		rater("existe deja", arrivee);
	else {
		if (nom != noeuds[a].nom)
			snprintf(noeuds[a].nom, MAX_NOM, "%s", nom);
		noeuds[a].parent = parent;
	}
}

static void faire(Commande c)
{
	static const char *const BOUTS[] = {"a", "phare", ".txt", "no", "e", "zzz", "nuit >", "Mes notes", "o"};
	static const char *const FAUTES[] = {"sl", "CD", "cat/", "mk dir", "pwd.", "exit"};
	char chemin[MAX_LONG];
	switch (c) {
		case PWD:
			donner("pwd\n");
			chemin_entier(ici, chemin);
			attendre("%s\n", chemin);
			break;
		case CD: aller(0); break;
		case CD_SEUL:
			donner("cd\n");
			ici = maison;
			break;
		case LS: aller(1); break;
		case MKDIR: fabriquer(); break;
		case ECHO: dire_echo(0); break;
		case VERS_FICHIER: dire_echo(1); break;
		case CAT: lire(0); break;
		case CAT_VERS: lire(1); break;
		case RM: supprimer(); break;
		case MV: deplacer(); break;
		case FIND: {
			const char *mot = BOUTS[hasard(0, 8)];
			donner("find");
			ecrire_mot(mot);
			donner("\n");
			chercher(mot);
			break;
		}
		case INCONNUE: {
			const char *mot = FAUTES[hasard(0, 5)];
			const char *g = strchr(mot, ' ') ? variante("guillemet") : "";
			donner("%s%s%s%s\n", g, mot, g, hasard(0, 1) ? " a" : "");
			rater("commande inconnue", mot);
			break;
		}
		default: donner(hasard(0, 1) ? "\n" : "   \n");
	}
}

static void neuf(void)
{
	nb_noeuds = rate = 0;
	creer(0, "", 1);
	maison = creer(0, variante("maison") + 1, 1);
	ici = maison;
}

static void ecrire_cas(const Recette *r)
{
	int total = 0;
	nouveau_cas(dire(r->famille, r->family));
	neuf();
	guillemets = r->guillemets;
	perdus = r->perdus;
	for (int i = 0; i < NB_COMMANDES; i++)
		total += r->poids[i];
	for (int reste = hasard(r->longueur[0], r->longueur[1]); reste > 0; reste--) {
		int n = hasard(1, total);
		int c = 0;
		while (n > r->poids[c])
			n -= r->poids[c++];
		faire((Commande)c);
	}
	attendre_code(rate);
}

static void premier_exemple(void)
{
	nouveau_cas("exemple");
	donner("mkdir photos\necho le phare de nuit > photos/liste.txt\nls\ncd photos\npwd\ncat liste.txt\ncat vide.txt\n");
	attendre("photos%s\n%s/photos\nle phare de nuit\n%s : introuvable : vide.txt\n", variante("marque"), variante("maison"), variante("erreur"));
	attendre_code(1);
}

int main(int nombre, char **mots)
{
	static const Recette RECETTES[] = {
		{"se déplacer", "moving around", {4, 14}, 0, 0, {[PWD] = 3, [CD] = 4, [CD_SEUL] = 1, [LS] = 3, [MKDIR] = 5}},
		{"afficher des mots", "printing words", {1, 6}, 10, 0, {[ECHO] = 5, [VIDE] = 1}},
		{"écrire et relire", "writing and reading", {4, 16}, 0, 0, {[MKDIR] = 2, [VERS_FICHIER] = 6, [CAT] = 5, [LS] = 2, [CD] = 1}},
		{"des guillemets partout", "groups everywhere", {4, 14}, 70, 0, {[ECHO] = 3, [MKDIR] = 3, [VERS_FICHIER] = 3, [CAT] = 3, [LS] = 2, [CD] = 2}},
		{"copier avec cat", "copying with cat", {8, 20}, 5, 0, {[MKDIR] = 1, [VERS_FICHIER] = 4, [CAT_VERS] = 5, [CAT] = 3}},
		{"supprimer", "removing", {8, 24}, 10, 10, {[MKDIR] = 5, [VERS_FICHIER] = 4, [RM] = 6, [LS] = 3, [CD] = 2}},
		{"déplacer et renommer", "moving and renaming", {10, 26}, 10, 10, {[MKDIR] = 5, [VERS_FICHIER] = 4, [MV] = 8, [LS] = 3, [CD] = 2, [FIND] = 1, [CAT] = 1}},
		{"chercher", "searching", {8, 24}, 10, 0, {[MKDIR] = 6, [VERS_FICHIER] = 5, [FIND] = 5, [CD] = 3}},
		{"des erreurs", "errors", {6, 20}, 10, 45, {[PWD] = 1, [CD] = 3, [LS] = 2, [MKDIR] = 5, [VERS_FICHIER] = 4, [CAT] = 3, [CAT_VERS] = 2, [RM] = 3, [MV] = 3, [INCONNUE] = 2}},
		{"une longue soirée", "a long evening", {60, 110}, 15, 8, {[PWD] = 4, [CD] = 8, [CD_SEUL] = 2, [LS] = 6, [MKDIR] = 12, [ECHO] = 4, [VERS_FICHIER] = 12, [CAT] = 6, [CAT_VERS] = 4, [RM] = 8, [MV] = 9, [FIND] = 4, [INCONNUE] = 1, [VIDE] = 2}}};
	if (!commencer(nombre, mots)) {
		premier_exemple();
		ecrire_cas(&RECETTES[3]);
		ecrire_cas(&RECETTES[6]);
		ecrire_cas(&RECETTES[8]);
	}
	for (int i = 0; encore(); i++)
		ecrire_cas(&RECETTES[i % 10]);
	return terminer();
}
