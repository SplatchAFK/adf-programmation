#include "controle.h"

enum { MAX_PAGES = 24, MAX_RENVOIS = 8, MAX_CONTENU = 700, MAX_ECRIT = 400 };

typedef struct {
	char chemin[80];
	const char *type;
	char contenu[MAX_CONTENU];
} Page;

typedef struct {
	char chemin[80];
	char vers[80];
} Renvoi;

typedef enum { D_PAGE, D_ACCUEIL, D_QUESTION, D_CODE, D_ABSENTE, D_RENVOI, D_METHODE, D_INTERDIT, D_LIGNE, D_SANS_HOTE, D_POURCENT, D_FERMER, D_ANCIENNE, NB_DEMANDES } Genre;

typedef struct {
	const char *famille;
	const char *family;
	int pages[2];
	int demandes[2];
	int accents;
	int tete;
	int poids[NB_DEMANDES];
} Recette;

static const char *const MOTS[] = {"phare", "marée", "carte", "étoile", "voilier", "île", "vent", "nord", "lampe", "forêt", "sentier", "neige", "café", "radio", "plume", "pont"};
static const char *const NOMS[] = {"phare", "carte", "notes", "plan", "photo", "contact", "blog", "menu"};
static const char *const DOSSIERS[] = {"", "", "/docs", "/images", "/blog/hiver"};
static const char *const TYPES[][2] = {{".html", "text/html"}, {".txt", "text/plain"}, {".css", "text/css"}, {".js", "text/javascript"}};

static Page pages[MAX_PAGES];
static Renvoi renvois[MAX_RENVOIS];
static int nb_pages;
static int nb_renvois;
static int accents;
static int ferme;

static const char *mot(void)
{
	const char *choisi;
	do
		choisi = MOTS[hasard(0, (int)(sizeof MOTS / sizeof *MOTS) - 1)];
	while (!accents && strpbrk(choisi, "\xC3"));
	return choisi;
}

static void ajouter_page(const char *chemin, const char *type, int longueur)
{
	Page *p = &pages[nb_pages++];
	int html = strcmp(type, "text/html") == 0;
	size_t n = 0;
	snprintf(p->chemin, sizeof p->chemin, "%s", chemin);
	p->type = type;
	*p->contenu = '\0';
	if (!longueur)
		return;
	if (html)
		n += (size_t)sprintf(p->contenu, "<h1>%s</h1>", mot());
	for (int i = 0; i < longueur && n < MAX_CONTENU - 40; i++)
		n += (size_t)sprintf(p->contenu + n, "%s%s", i || html ? " " : "", mot());
	donner("page %s %s %s\n", p->chemin, p->type, p->contenu);
}

static void vider_page(void)
{
	donner("page %s %s \n", pages[nb_pages - 1].chemin, pages[nb_pages - 1].type);
}

static void batir_site(int nombre)
{
	char chemin[80];
	nb_pages = nb_renvois = ferme = 0;
	snprintf(chemin, sizeof chemin, "/%s", variante("accueil"));
	ajouter_page(chemin, "text/html", hasard(1, 6));
	for (int i = 1; i < nombre; i++) {
		const char *dossier = DOSSIERS[hasard(0, 4)];
		int t = hasard(0, 3);
		int vide = hasard(1, 12) == 1;
		if (*dossier && hasard(0, 3) == 0)
			snprintf(chemin, sizeof chemin, "%s/%s", dossier, variante("accueil"));
		else
			snprintf(chemin, sizeof chemin, "%s/%s%s%d%s", dossier, NOMS[hasard(0, 7)], hasard(0, 9) ? "" : "..", i, TYPES[t][0]);
		int deja = 0;
		for (int j = 0; j < nb_pages; j++)
			deja |= strcmp(pages[j].chemin, chemin) == 0;
		if (deja)
			continue;
		ajouter_page(chemin, strstr(chemin, ".html") ? "text/html" : TYPES[t][1], vide ? 0 : hasard(1, hasard(0, 5) ? 12 : 80));
		if (vide)
			vider_page();
	}
	for (int i = hasard(0, 3) + nombre / 6; i >= 0 && nb_renvois < MAX_RENVOIS; i--) {
		Renvoi *r = &renvois[nb_renvois++];
		snprintf(r->chemin, sizeof r->chemin, "/ancien%s%d", hasard(0, 1) ? "/page" : "", nb_renvois);
		snprintf(r->vers, sizeof r->vers, "%s", pages[hasard(0, nb_pages - 1)].chemin);
		donner("renvoi %s %s\n", r->chemin, r->vers);
	}
	donner("---\n");
}

static const char *nom_code(int code)
{
	return code == 200 ? "OK" : code == 301 ? "Moved Permanently" : code == 302 ? "Found" : code == 307 ? "Temporary Redirect" : code == 308 ? "Permanent Redirect"
		: code == 400 ? "Bad Request" : code == 403 ? "Forbidden" : code == 404 ? "Not Found" : "Method Not Allowed";
}

static void repondre(int code, const char *type, const char *vers, const char *contenu, int tete, int fermer)
{
	if (ferme)
		return;
	attendre("HTTP/1.1 %d %s\nServer: %s\n", code, nom_code(code), variante("serveur"));
	if (type)
		attendre("Content-Type: %s\n", type);
	if (vers)
		attendre("Location: %s\n", vers);
	if (code == 405)
		attendre("Allow: GET, HEAD\n");
	if (fermer)
		attendre("Connection: close\n");
	attendre("Content-Length: %d\n\n", (int)strlen(contenu));
	if (*contenu && !tete)
		attendre("%s\n", contenu);
	ferme = fermer;
}

static void coder(const char *chemin, char *ecrit, int sur_dix)
{
	size_t n = 0;
	for (; *chemin && n < MAX_ECRIT - 60; chemin++)
		if (*chemin != '/' && hasard(1, 10) <= sur_dix)
			n += (size_t)sprintf(ecrit + n, hasard(0, 1) ? "%%%02x" : "%%%02X", (unsigned char)*chemin);
		else
			ecrit[n++] = *chemin;
	ecrit[n] = '\0';
}

static const char *au_choix(const char *a, const char *b, const char *c)
{
	int n = hasard(0, 2);
	return n == 0 ? a : n == 1 ? b : c;
}

static void ecrire_entete(const char *nom, const char *valeur)
{
	donner("%s:%s%s%s\n", nom, au_choix(" ", " ", hasard(0, 1) ? "" : "   "), valeur, hasard(0, 9) ? "" : "  ");
}

static void demander(const char *ligne, int hote, const char *connexion, int corps)
{
	static const char *const PIEGES[] = {"GET /piege HTTP/1.1\n", "Host: ailleurs\n", "\n", "nom=ada&age=36\n", "Connection: close\n"};
	char texte[400] = "";
	char taille[16];
	for (int i = hasard(0, 9); i > 7; i--)
		donner("\n");
	donner("%s\n", ligne);
	if (hasard(0, 2) == 0)
		ecrire_entete("User-Agent", "essai/1.0");
	if (hote)
		ecrire_entete(au_choix("Host", "host", "HOST"), au_choix("localhost", "localhost:8080", "atlas.test"));
	if (hasard(0, 4) == 0)
		ecrire_entete("Cookie", "theme=nuit; Connection: close");
	if (*connexion)
		ecrire_entete(au_choix("Connection", "connection", "CONNECTION"), connexion);
	if (corps) {
		for (int i = hasard(1, 5); i > 0; i--)
			strcat(texte, PIEGES[hasard(0, 4)]);
		snprintf(taille, sizeof taille, "%d", (int)strlen(texte));
		ecrire_entete(au_choix("Content-Length", "content-length", "Content-length"), taille);
	}
	donner("\n%s", texte);
}

static void poser_demande(Genre genre, int tete)
{
	const Page *p = &pages[hasard(0, nb_pages - 1)];
	const char *methode = hasard(1, 100) <= tete ? "HEAD" : "GET";
	const char *version = "HTTP/1.1";
	const char *connexion = hasard(0, 5) ? "" : "keep-alive";
	char chemin[MAX_ECRIT];
	char ligne[MAX_ECRIT + 40];
	int code = 200;
	int fermer = 0;
	int corps = hasard(0, 14) == 0;
	int cache = 0;
	const char *vers = NULL;
	snprintf(chemin, sizeof chemin, "%s", p->chemin);
	if (genre == D_ACCUEIL) {
		char *fin = strrchr(chemin, '/');
		snprintf(fin + 1, sizeof chemin - (size_t)(fin + 1 - chemin), "%s", variante("accueil"));
		p = NULL;
		for (int i = 0; i < nb_pages; i++)
			if (strcmp(pages[i].chemin, chemin) == 0)
				p = &pages[i];
		code = p ? 200 : 404;
		fin[1] = '\0';
	} else if (genre == D_CODE)
		cache = 5;
	else if (genre == D_ABSENTE) {
		code = 404;
		snprintf(chemin, sizeof chemin, "%s", au_choix("/nulle-part.html", "/docs/rien..txt", "/ANCIEN"));
	} else if (genre == D_RENVOI) {
		const Renvoi *r = &renvois[hasard(0, nb_renvois - 1)];
		code = atoi(variante("renvoi"));
		vers = r->vers;
		snprintf(chemin, sizeof chemin, "%s", r->chemin);
		cache = hasard(0, 3) ? 0 : 3;
	} else if (genre == D_INTERDIT || (genre == D_METHODE && hasard(0, 4) == 0)) {
		code = 403;
		snprintf(chemin, sizeof chemin, "%s", au_choix("/../secret.txt", "/docs/../../cles", "/images/.."));
		cache = hasard(0, 1) ? 0 : 6;
	} else if (genre == D_ANCIENNE) {
		version = "HTTP/1.0";
		fermer = 1;
	} else if (genre == D_FERMER) {
		connexion = au_choix("close", "Close", "CLOSE");
		fermer = 1;
	}
	if (genre == D_METHODE) {
		methode = au_choix("POST", "DELETE", hasard(0, 1) ? "PUT" : "get");
		code = 405;
		corps = hasard(0, 2) > 0;
	}
	char ecrit[MAX_ECRIT];
	coder(chemin, ecrit, cache);
	if (genre == D_QUESTION || hasard(0, 19) == 0)
		strcat(ecrit, au_choix("?page=2", "?q=../secret&n=%20", "?/docs/?a=b"));
	if (genre == D_LIGNE || genre == D_SANS_HOTE || genre == D_POURCENT) {
		code = 400;
		fermer = 1;
	}
	if (genre == D_POURCENT)
		snprintf(ecrit + strcspn(ecrit, "?"), 24, "%s", au_choix("%", "%4", "%zz.txt"));
	snprintf(ligne, sizeof ligne, "%s %s %s", methode, ecrit, version);
	if (genre == D_LIGNE)
		switch (hasard(0, 4)) {
			case 0: snprintf(ligne, sizeof ligne, "%s %s", methode, ecrit); break;
			case 1: snprintf(ligne, sizeof ligne, "%s %s HTTP/1.1 vite", methode, ecrit); break;
			case 2: snprintf(ligne, sizeof ligne, "%s %s HTTP/1.1", methode, ecrit + 1); break;
			case 3: snprintf(ligne, sizeof ligne, "%s %s HTTP/3", methode, ecrit); break;
			default: snprintf(ligne, sizeof ligne, "%s  %s HTTP/1.1", methode, ecrit);
		}
	demander(ligne, genre != D_SANS_HOTE && (genre != D_ANCIENNE || hasard(0, 1)), connexion, corps);
	repondre(code, code >= 300 && code < 400 ? NULL : code == 200 ? p->type : "text/plain", vers,
		code == 200 ? p->contenu : code == 400 ? "requete invalide" : code == 403 ? "interdit" : code == 404 ? variante("absent") : code == 405 ? "methode refusee" : "", code != 400 && strcmp(methode, "HEAD") == 0, fermer);
}

static Genre tirer(const int *poids)
{
	int total = 0;
	for (int i = 0; i < NB_DEMANDES; i++)
		total += poids[i];
	int n = hasard(1, total);
	int i = 0;
	while (n > poids[i])
		n -= poids[i++];
	return (Genre)i;
}

static void ecrire_cas(const Recette *r)
{
	accents = r->accents;
	nouveau_cas(dire(r->famille, r->family));
	batir_site(hasard(r->pages[0], r->pages[1]));
	for (int i = hasard(r->demandes[0], r->demandes[1]); i > 0; i--)
		poser_demande(tirer(r->poids), r->tete);
}

static void premier_exemple(void)
{
	accents = nb_pages = nb_renvois = ferme = 0;
	nouveau_cas("exemple");
	donner("page /%s text/html <h1>Bonjour</h1>\npage /docs/plan.txt text/plain Le plan du site\nrenvoi /ancien /docs/plan.txt\n---\n", variante("accueil"));
	donner("GET /docs/plan.txt HTTP/1.1\nHost: localhost\n\nGET / HTTP/1.1\nHost: localhost\n\nGET /ancien HTTP/1.1\nHost: localhost\n\nHEAD /oubli.html HTTP/1.1\nHost: localhost\n\n");
	repondre(200, "text/plain", NULL, "Le plan du site", 0, 0);
	repondre(200, "text/html", NULL, "<h1>Bonjour</h1>", 0, 0);
	repondre(atoi(variante("renvoi")), NULL, "/docs/plan.txt", "", 0, 0);
	repondre(404, "text/plain", NULL, variante("absent"), 1, 0);
}

int main(int nombre, char **mots)
{
	static const Recette RECETTES[] = {
		{"une seule page", "one single page", {1, 3}, {1, 1}, 0, 0, {[D_PAGE] = 1}},
		{"plusieurs demandes à la suite", "several requests in a row", {3, 8}, {2, 6}, 0, 20, {[D_PAGE] = 3, [D_ACCUEIL] = 2}},
		{"des pages absentes et des renvois", "missing pages and redirects", {2, 8}, {1, 6}, 0, 20, {[D_PAGE] = 1, [D_ABSENTE] = 2, [D_RENVOI] = 3}},
		{"des accents", "accents", {2, 6}, {1, 4}, 1, 20, {[D_PAGE] = 1}},
		{"des questions et des codes %", "question marks and % codes", {2, 8}, {1, 5}, 0, 10, {[D_QUESTION] = 2, [D_CODE] = 3, [D_ACCUEIL] = 1}},
		{"des méthodes refusées et des corps", "refused methods and bodies", {2, 6}, {2, 6}, 0, 10, {[D_PAGE] = 2, [D_METHODE] = 4}},
		{"des chemins interdits", "forbidden paths", {2, 6}, {1, 5}, 0, 20, {[D_PAGE] = 1, [D_INTERDIT] = 4}},
		{"des demandes abîmées", "broken requests", {2, 6}, {2, 6}, 0, 10, {[D_PAGE] = 3, [D_LIGNE] = 3, [D_SANS_HOTE] = 2, [D_POURCENT] = 2}},
		{"la connexion se ferme", "the connection closes", {2, 6}, {2, 6}, 0, 20, {[D_PAGE] = 3, [D_FERMER] = 2, [D_ANCIENNE] = 2}},
		{"une grosse journée", "a busy day", {8, 20}, {15, 30}, 1, 20, {[D_PAGE] = 16, [D_ACCUEIL] = 6, [D_QUESTION] = 6, [D_CODE] = 6, [D_ABSENTE] = 6, [D_RENVOI] = 6, [D_METHODE] = 8, [D_INTERDIT] = 5, [D_POURCENT] = 1, [D_FERMER] = 1}}};
	if (!commencer(nombre, mots)) {
		premier_exemple();
		ecrire_cas(&RECETTES[5]);
		ecrire_cas(&RECETTES[4]);
		ecrire_cas(&RECETTES[7]);
	}
	for (int i = 0; encore(); i++)
		ecrire_cas(&RECETTES[i % 10]);
	return terminer();
}
