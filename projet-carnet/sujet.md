# Le carnet de bord

Un carnet de bord garde tout : ce que tu as fait, vu, compris. Le tien tient dans un petit programme, et il retrouve une note en une recherche.

Écris-le en Python, dans un fichier programme.py. C'est le projet idéal pour s'en servir vraiment : des listes, des dictionnaires, un tri et des dates.

# Ce que tu reçois

Ton programme lit une commande par ligne sur l'entrée standard, jusqu'à la fin :

    jour 2026-03-14
    noter vu un phare au loin {{marque}}mer
    noter repare la radio {{marque}}bord {{marque}}radio
    chercher phare

Le premier mot est la commande, le reste de la ligne va avec. Les mots sont séparés par un seul espace, et le texte n'a pas d'accent. Ignore les lignes vides.

# Écrire

- noter TEXTE : garde une note, avec la date du jour. Affiche note et son numéro. La première porte le numéro {{premier}}, puis on ajoute 1 à chaque fois. Un numéro ne sert jamais deux fois. Sans texte, affiche rien a noter.
- jour AAAA-MM-JJ : change la date du jour. N'affiche rien. Si cette date n'existe pas dans le calendrier, affiche date impossible et garde l'ancienne.
- effacer NUMERO : enlève la note, et affiche effacee et le numéro. Si aucune note ne porte ce numéro, affiche inconnue et ce que tu as reçu.

Avant la première commande jour, on est le 2026-01-01.

# Retrouver

- chercher MOT MOT... : montre les notes qui contiennent tous les mots, n'importe où dans le texte, sans tenir compte des majuscules. Il y a toujours au moins un mot.

Une ligne par note, avec son texte tel qu'il a été écrit :

    {{premier}} {{barre}} 2026-03-14 {{barre}} vu un phare au loin {{marque}}mer

Range-les ainsi :

1. d'abord celles où les mots apparaissent le plus de fois, en additionnant tous les mots
2. à égalité, la plus grande date d'abord
3. encore à égalité, le plus grand numéro d'abord

Montre {{maximum}} notes au plus. S'il en reste, ajoute une ligne avec encore et leur nombre. Si tu n'en trouves aucune, affiche rien trouve.

Dans une même note, on compte sans se chevaucher : « ana » est une seule fois dans « anana ».

# Ranger

Une étiquette est un mot qui commence par {{marque}}, avec au moins un signe derrière. Les majuscules ne comptent pas : écris-la toujours en minuscules.

- etiquettes : une ligne par étiquette, avec son nom, un espace, et le nombre de notes qui la portent. La plus portée d'abord, puis dans l'ordre des codes des caractères. Une note qui répète une étiquette compte une fois. S'il n'y en a pas, affiche aucune etiquette.
- resume : une ligne par mois qui a des notes, du plus ancien au plus récent : 2026-03, un espace, le nombre de notes. Si le carnet est vide, affiche carnet vide.

# Revenir en arrière

- annuler : défait le dernier noter ou le dernier effacer qui a marché, et affiche annule. Tu peux annuler plusieurs fois de suite, jusqu'au début. Une note effacée revient avec son numéro et sa date. S'il n'y a plus rien à défaire, affiche rien a annuler.

La commande jour ne s'annule pas.

Pour tout autre mot, affiche je ne comprends pas, puis ce mot.

# Comment c'est vérifié

Écris tdf dans ce dossier. Le Testeur des fous donne à ton programme 100 carnets tirés au hasard. Ils changent à chaque fois, et ton sujet n'est pas tout à fait le même que celui des autres. Le code de retour est toujours 0.

Un seul programme dans ce dossier. Si tu préfères un autre langage, il accepte aussi du C, programme.js ou programme.sh.

# Pour t'en servir vraiment

Une fois ton projet validé, fais-en ton outil : garde les notes dans un fichier, avec le module json, et relis-le au démarrage. Le Testeur ne le vérifie pas, c'est ton carnet.
