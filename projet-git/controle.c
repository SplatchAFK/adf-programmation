#include "controle.h"

enum { NB_FICHIERS = 8, NB_NOMS = 7, MAX_ETAPES = 200, MAX_HACHE = 4000 };

typedef const char *Arbre[NB_FICHIERS];

typedef struct {
	char numero[12];
	char message[80];
	int parents[2];
	Arbre arbre;
} Etape;

typedef enum { ECRIRE, EFFACER, ADD, COMMIT, TOUT, STATUS, LOG, BRANCHES, BRANCHE, SWITCH, MERGE, NB_GESTES } Geste;

typedef struct {
	const char *famille;
	const char *family;
	int longueur[2];
	int fichiers;
	int erreurs;
	int poids[NB_GESTES];
} Recette;

static const char *const FICHIERS[NB_FICHIERS] = {"LISEZMOI", "carte.txt", "journal.txt", "menu.txt", "notes.txt", "photo.txt", "plan.txt", "style.css"};
static const char *const NOMS[NB_NOMS] = {"essai", "nuit", "cuisine", "toit", "Jardin", "v2", "zinc"};
static const char *const MOTS[] = {"trois", "maisons", "le", "toit", "bleu", "rouge", "une", "porte", "vers", "nord", "x=1", "[ok]", "fin", "  deux", "carte"};

static Etape etapes[MAX_ETAPES];
static int nb_etapes;
static const char *branches[NB_NOMS + 1];
static int bouts[NB_NOMS + 1];
static int nb_branches;
static int ici;
static Arbre dossier;
static Arbre pret;
static int numero_message;
static int nb_fichiers;

static int pareil(const char *a, const char *b)
{
	return a == b || (a && b && strcmp(a, b) == 0);
}

static int memes(const Arbre a, const Arbre b)
{
	for (int i = 0; i < NB_FICHIERS; i++)
		if (!pareil(a[i], b[i]))
			return 0;
	return 1;
}

static const char *const *commit_ici(void)
{
	static const Arbre rien;
	return bouts[ici] < 0 ? rien : etapes[bouts[ici]].arbre;
}

static int propre(void)
{
	return memes(commit_ici(), pret) && memes(pret, dossier);
}

static const char *phrase(void)
{
	char texte[120] = "";
	for (int i = hasard(1, 4); i > 0; i--) {
		const char *mot = MOTS[hasard(0, (int)(sizeof MOTS / sizeof *MOTS) - 1)];
		sprintf(texte + strlen(texte), "%s%s", *texte ? " " : "", *texte ? mot : mot + strspn(mot, " "));
	}
	char *copie = malloc(strlen(texte) + 1);
	if (!copie)
		arreter("malloc");
	return strcpy(copie, texte);
}

static void numeroter(Etape *e)
{
	char texte[MAX_HACHE];
	size_t n = 0;
	unsigned long long h = strtoull(variante("depart"), NULL, 10);
	unsigned long long facteur = strtoull(variante("facteur"), NULL, 10);
	for (int i = 0; i < 2; i++)
		if (e->parents[i] >= 0)
			n += (size_t)sprintf(texte + n, "parent %s\n", etapes[e->parents[i]].numero);
	n += (size_t)sprintf(texte + n, "message %s\n", e->message);
	for (int i = 0; i < NB_FICHIERS; i++)
		if (e->arbre[i])
			n += (size_t)sprintf(texte + n, "%s=%s\n", FICHIERS[i], e->arbre[i]);
	for (size_t i = 0; i < n; i++)
		h = (h * facteur + (unsigned char)texte[i]) % 4294967296ULL;
	sprintf(e->numero, "%08llx", h);
}

static void enregistrer(const Arbre arbre, const char *message, int autre)
{
	if (nb_etapes == MAX_ETAPES)
		arreter("trop d'etapes");
	Etape *e = &etapes[nb_etapes];
	snprintf(e->message, sizeof e->message, "%s", message);
	e->parents[0] = bouts[ici];
	e->parents[1] = autre;
	memmove(e->arbre, arbre, sizeof e->arbre);
	numeroter(e);
	bouts[ici] = nb_etapes++;
	memcpy(pret, e->arbre, sizeof pret);
	attendre("[%s %s] %s\n", branches[ici], e->numero, e->message);
}

static void ancetres(int etape, char vus[MAX_ETAPES])
{
	memset(vus, 0, MAX_ETAPES);
	if (etape >= 0)
		vus[etape] = 1;
	for (int i = etape; i >= 0; i--)
		for (int p = 0; vus[i] && p < 2; p++)
			if (etapes[i].parents[p] >= 0)
				vus[etapes[i].parents[p]] = 1;
}

static void poser(int etape)
{
	memcpy(dossier, etapes[etape].arbre, sizeof dossier);
	memcpy(pret, etapes[etape].arbre, sizeof pret);
}

static void ecrire(int f, const char *contenu)
{
	donner("ecrire %s %s\n", FICHIERS[f], contenu);
	dossier[f] = contenu;
}

static void ajouter(int f)
{
	donner("add %s\n", FICHIERS[f]);
	if (!dossier[f] && !pret[f])
		attendre("inconnu %s\n", FICHIERS[f]);
	else
		pret[f] = dossier[f];
}

static void valider(const char *debut)
{
	char message[80];
	snprintf(message, sizeof message, "%s %d", debut, ++numero_message);
	donner("commit %s\n", message);
	if (memes(commit_ici(), pret))
		attendre("rien a enregistrer\n");
	else
		enregistrer(pret, message, -1);
}

static void tout_valider(void)
{
	for (int f = 0; f < NB_FICHIERS; f++)
		if (!pareil(dossier[f], pret[f]))
			ajouter(f);
	if (!memes(commit_ici(), pret))
		valider(phrase());
}

static void regarder(void)
{
	const char *const *avant = commit_ici();
	donner("status\n");
	attendre("branche %s\n", branches[ici]);
	if (propre()) {
		attendre("rien a signaler\n");
		return;
	}
	for (int i = 0; i < NB_FICHIERS; i++) {
		char x = pareil(avant[i], pret[i]) ? ' ' : !avant[i] ? 'A' : !pret[i] ? 'D' : 'M';
		char y = !pret[i] || pareil(pret[i], dossier[i]) ? ' ' : !dossier[i] ? 'D' : 'M';
		if (x != ' ' || y != ' ')
			attendre("%c%c %s\n", x, y, FICHIERS[i]);
	}
	for (int i = 0; i < NB_FICHIERS; i++)
		if (dossier[i] && !pret[i])
			attendre("?? %s\n", FICHIERS[i]);
}

static void raconter(void)
{
	donner("log\n");
	if (bouts[ici] < 0)
		attendre("aucun commit\n");
	for (int e = bouts[ici]; e >= 0; e = etapes[e].parents[0])
		attendre("%s %s\n", etapes[e].numero, etapes[e].message);
}

static int trouver(const char *nom)
{
	for (int i = 0; i < nb_branches; i++)
		if (strcmp(branches[i], nom) == 0)
			return i;
	return -1;
}

static void lister(void)
{
	int faits[NB_NOMS + 1] = {0};
	donner("branch\n");
	if (bouts[ici] < 0) {
		attendre("aucun commit\n");
		return;
	}
	for (int n = 0; n < nb_branches; n++) {
		int petit = -1;
		for (int i = 0; i < nb_branches; i++)
			if (!faits[i] && (petit < 0 || strcmp(branches[i], branches[petit]) < 0))
				petit = i;
		faits[petit] = 1;
		attendre("%s %s\n", petit == ici ? "*" : " ", branches[petit]);
	}
}

static void creer(const char *nom)
{
	donner("branch %s\n", nom);
	if (bouts[ici] < 0)
		attendre("aucun commit\n");
	else if (trouver(nom) >= 0)
		attendre("existe deja %s\n", nom);
	else {
		branches[nb_branches] = nom;
		bouts[nb_branches++] = bouts[ici];
	}
}

static void changer(const char *nom)
{
	int b = trouver(nom);
	donner("switch %s\n", nom);
	if (b < 0)
		attendre("inconnu %s\n", nom);
	else if (b == ici)
		attendre("deja sur %s\n", nom);
	else if (!propre())
		attendre("enregistre d'abord\n");
	else {
		ici = b;
		poser(bouts[ici]);
		attendre("sur %s\n", nom);
	}
}

static void fusionner(const char *nom)
{
	char miens[MAX_ETAPES];
	char siens[MAX_ETAPES];
	char message[80];
	Arbre fin;
	int b = trouver(nom);
	int conflits = 0;
	donner("merge %s\n", nom);
	if (b < 0 || !propre()) {
		attendre(b < 0 ? "inconnu %s\n" : "enregistre d'abord\n", nom);
		return;
	}
	ancetres(bouts[ici], miens);
	ancetres(bouts[b], siens);
	if (miens[bouts[b]]) {
		attendre("deja a jour\n");
		return;
	}
	if (siens[bouts[ici]]) {
		bouts[ici] = bouts[b];
		poser(bouts[ici]);
		attendre("avance vers %s\n", etapes[bouts[ici]].numero);
		return;
	}
	int base = nb_etapes - 1;
	while (!miens[base] || !siens[base])
		base--;
	for (int i = 0; i < NB_FICHIERS; i++) {
		const char *a = etapes[bouts[ici]].arbre[i];
		const char *autre = etapes[bouts[b]].arbre[i];
		const char *avant = etapes[base].arbre[i];
		fin[i] = pareil(a, avant) ? autre : a;
		if (!pareil(a, autre) && !pareil(a, avant) && !pareil(autre, avant)) {
			attendre("conflit %s\n", FICHIERS[i]);
			conflits++;
		}
	}
	if (conflits)
		return;
	snprintf(message, sizeof message, "merge %s", nom);
	enregistrer(fin, message, bouts[b]);
	poser(bouts[ici]);
}

static int un_fichier(int present)
{
	int choisi = -1;
	int nombre = 0;
	for (int i = 0; i < nb_fichiers; i++)
		if ((!present || dossier[i]) && hasard(0, nombre++) == 0)
			choisi = i;
	return choisi;
}

static const char *une_branche(int connue)
{
	return connue ? branches[hasard(0, nb_branches - 1)] : NOMS[hasard(0, NB_NOMS - 1)];
}

static int fichier_change(void)
{
	int choisi = -1;
	int nombre = 0;
	for (int i = 0; i < NB_FICHIERS; i++)
		if (!pareil(dossier[i], pret[i]) && hasard(0, nombre++) == 0)
			choisi = i;
	return choisi;
}

static void faire(Geste g, int erreurs)
{
	int f;
	int rate = hasard(1, 100) <= erreurs;
	if (g >= BRANCHE && bouts[ici] < 0 && !(g == BRANCHE && rate)) {
		if (!un_fichier(1) || un_fichier(1) < 0)
			ecrire(un_fichier(0), phrase());
		tout_valider();
	}
	switch (g) {
		case ECRIRE: ecrire(un_fichier(0), phrase()); break;
		case EFFACER:
			f = un_fichier(1);
			if (f >= 0) {
				donner("effacer %s\n", FICHIERS[f]);
				dossier[f] = NULL;
			}
			break;
		case ADD:
			f = fichier_change();
			ajouter(rate || f < 0 ? un_fichier(0) : f);
			break;
		case COMMIT: valider(phrase()); break;
		case TOUT: tout_valider(); break;
		case STATUS: regarder(); break;
		case LOG: raconter(); break;
		case BRANCHES: lister(); break;
		case BRANCHE: creer(une_branche(rate)); break;
		default:
			if (!rate)
				tout_valider();
			if (g == SWITCH)
				changer(une_branche(!rate || hasard(0, 1)));
			else
				fusionner(une_branche(!rate || hasard(0, 1)));
	}
}

static void neuf(int fichiers)
{
	nb_etapes = ici = numero_message = 0;
	nb_branches = 1;
	branches[0] = variante("branche");
	bouts[0] = -1;
	nb_fichiers = fichiers;
	memset(dossier, 0, sizeof dossier);
	memset(pret, 0, sizeof pret);
}

static void ecrire_cas(const Recette *r)
{
	int total = 0;
	nouveau_cas(dire(r->famille, r->family));
	neuf(r->fichiers);
	for (int i = 0; i < NB_GESTES; i++)
		total += r->poids[i];
	for (int reste = hasard(r->longueur[0], r->longueur[1]); reste > 0; reste--) {
		int n = hasard(1, total);
		int g = 0;
		while (n > r->poids[g])
			n -= r->poids[g++];
		faire((Geste)g, r->erreurs);
	}
	regarder();
	raconter();
}

static void premier_exemple(void)
{
	nouveau_cas("exemple");
	neuf(NB_FICHIERS);
	ecrire(6, "trois maisons");
	regarder();
	ajouter(6);
	valider("premier plan");
	creer("toit");
	ecrire(4, "le toit est bleu");
	ajouter(4);
	valider("les couleurs");
	changer("toit");
	ecrire(6, "quatre maisons");
	ajouter(6);
	valider("une de plus");
	fusionner(variante("branche"));
	raconter();
}

int main(int nombre, char **mots)
{
	static const Recette RECETTES[] = {
		{"préparer et enregistrer", "staging and saving", {2, 10}, 4, 0, {[ECRIRE] = 5, [ADD] = 5, [COMMIT] = 3}},
		{"regarder l'état", "looking at the status", {3, 12}, 5, 0, {[ECRIRE] = 5, [EFFACER] = 2, [ADD] = 4, [COMMIT] = 2, [STATUS] = 4}},
		{"lire l'historique", "reading the history", {4, 14}, 4, 0, {[ECRIRE] = 3, [TOUT] = 4, [LOG] = 2, [COMMIT] = 1}},
		{"effacer des fichiers", "erasing files", {6, 18}, 4, 0, {[ECRIRE] = 5, [EFFACER] = 4, [ADD] = 5, [COMMIT] = 3, [STATUS] = 1}},
		{"créer des branches", "creating branches", {5, 16}, 4, 0, {[ECRIRE] = 3, [TOUT] = 2, [BRANCHE] = 4, [BRANCHES] = 2, [SWITCH] = 3}},
		{"passer d'une branche à l'autre", "moving between branches", {8, 24}, 5, 0, {[ECRIRE] = 5, [EFFACER] = 1, [TOUT] = 2, [BRANCHE] = 3, [SWITCH] = 6, [LOG] = 1}},
		{"fusionner", "merging", {12, 30}, 8, 0, {[ECRIRE] = 7, [EFFACER] = 1, [TOUT] = 1, [BRANCHE] = 3, [SWITCH] = 6, [MERGE] = 4}},
		{"des conflits", "conflicts", {14, 34}, 3, 0, {[ECRIRE] = 8, [EFFACER] = 1, [BRANCHE] = 2, [SWITCH] = 6, [MERGE] = 5}},
		{"des erreurs", "errors", {8, 22}, 5, 60, {[ECRIRE] = 4, [EFFACER] = 1, [ADD] = 3, [COMMIT] = 2, [BRANCHE] = 3, [BRANCHES] = 1, [SWITCH] = 4, [MERGE] = 3, [LOG] = 1}},
		{"six mois de travail", "six months of work", {60, 110}, 8, 6, {[ECRIRE] = 18, [EFFACER] = 2, [ADD] = 4, [COMMIT] = 2, [TOUT] = 2, [STATUS] = 1, [LOG] = 1, [BRANCHES] = 1, [BRANCHE] = 4, [SWITCH] = 14, [MERGE] = 9}}};
	if (!commencer(nombre, mots)) {
		premier_exemple();
		ecrire_cas(&RECETTES[1]);
		ecrire_cas(&RECETTES[7]);
		ecrire_cas(&RECETTES[8]);
	}
	for (int i = 0; encore(); i++)
		ecrire_cas(&RECETTES[i % 10]);
	return terminer();
}
