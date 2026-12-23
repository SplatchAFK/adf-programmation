# Refais un terminal

Écris un terminal qui a ses propres dossiers et ses propres fichiers. Rien n'est écrit sur ton disque : tout vit dans la mémoire de ton programme, et tout disparaît à la fin.

Prends le langage que tu veux.

# Ce que tu reçois

Ton programme lit une commande par ligne sur l'entrée standard, jusqu'à la fin :

    mkdir photos
    cd photos
    echo le phare de nuit > liste.txt
    ls

Au départ, il y a deux dossiers : la racine / et {{maison}}, qui est vide. Tu commences dans {{maison}}.

# Découper une ligne

- Les mots sont séparés par un ou plusieurs espaces. Une ligne vide ne fait rien.
- Le signe {{guillemet}} ouvre et ferme un groupe. Dans un groupe, les espaces et le signe > sont des caractères comme les autres.
- Un groupe peut toucher d'autres caractères : mes{{guillemet}} notes{{guillemet}} donne le seul mot « mes notes ». Un groupe vide, {{guillemet}}{{guillemet}}, donne un mot vide.
- En dehors d'un groupe, > et >> sont toujours des signes à part, même collés à un mot.

Tous les groupes ouverts sont fermés, et chaque commande a le bon nombre de mots.

# Lire un chemin

Un chemin qui commence par / part de la racine. Les autres partent du dossier où tu es. On avance morceau par morceau, entre les / :

- « . » reste sur place, « .. » remonte d'un dossier. Remonter depuis la racine laisse à la racine.
- plusieurs / à la suite comptent comme un seul
- si un morceau n'existe pas, ou s'il faut traverser un fichier, c'est « introuvable »

Les noms n'utilisent que des lettres sans accent, des chiffres, des espaces et des signes simples.

# Les commandes

- pwd : affiche le chemin du dossier où tu es
- cd CHEMIN : va dans ce dossier. cd tout seul retourne dans {{maison}}.
- ls ou ls CHEMIN : affiche ce que contient le dossier, un nom par ligne, dans l'ordre des codes des caractères (les majuscules avant les minuscules). Un dossier est suivi du signe {{marque}}.
- mkdir CHEMIN : crée un dossier. Celui qui doit le contenir existe déjà, sinon c'est « introuvable ».
- echo MOTS : affiche les mots séparés par un seul espace, puis un retour à la ligne
- cat CHEMIN : affiche le contenu d'un fichier
- rm CHEMIN : supprime un fichier, ou un dossier vide
- mv A B : si B est un dossier qui existe, déplace A dedans en gardant son nom. Sinon, A devient B.
- find MOT : affiche le chemin complet de tout ce qui se trouve sous le dossier où tu es, à n'importe quelle profondeur, et dont le nom contient MOT. Trie ces chemins dans l'ordre des codes des caractères.

# Écrire dans un fichier

echo et cat peuvent finir par > CHEMIN ou >> CHEMIN. Au lieu de s'afficher, le texte va dans le fichier.

- > remplace tout le contenu, >> ajoute à la fin. Le fichier est créé s'il n'existe pas.
- Lis d'abord, écris ensuite : cat a > a ne change rien.
- Si cat échoue, le fichier d'arrivée n'est pas touché.

# Les erreurs

Une commande qui échoue ne change rien et affiche une seule ligne :

    {{erreur}} : introuvable : photos/vide.txt

Le dernier morceau est le mot tel que tu l'as reçu, sans les guillemets. Vérifie dans l'ordre de la liste.

- introuvable : le chemin ne mène à rien, ou le dossier qui doit contenir le nouveau nom n'existe pas
- pas un dossier : cd ou ls sur un fichier
- pas un fichier : cat sur un dossier, ou > et >> vers un dossier
- existe deja : mkdir vers un nom déjà pris
- interdit : rm sur le dossier où tu es, ou sur un dossier qui le contient
- pas vide : rm sur un dossier qui contient quelque chose
- commande inconnue : le premier mot n'est pas une commande. Affiche ce mot.

Pour mv, vérifie dans cet ordre : A introuvable, A interdit (tu es dedans), B introuvable, B interdit (l'arrivée est A lui-même, ou se trouve dans A), B existe deja.

Le dossier {{maison}} n'est jamais supprimé ni déplacé par une commande qui réussit. mkdir, rm, mv et les fichiers d'arrivée ne reçoivent jamais un chemin qui finit par /, « . » ou « .. ».

# À la fin

Le code de retour est 0 si toutes les commandes ont réussi, 1 si au moins une a échoué.

# Comment c'est vérifié

Écris tdf dans ce dossier. Le Testeur des fous donne à ton programme 100 suites de commandes tirées au hasard. Elles changent à chaque fois, et ton sujet n'est pas tout à fait le même que celui des autres.

Un seul programme dans ce dossier : du C, ou programme.py, programme.js, programme.sh.
