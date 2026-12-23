# La radio brouillée

Une vieille radio capte un message. Il arrive en morceaux : des paquets dans le désordre, certains en double, certains abîmés, d'autres jamais arrivés.

Écris en C le programme qui remet le message en entier.

# Ce que tu reçois

Ton programme lit l'entrée standard jusqu'à la fin. Il y a un paquet par ligne :

    numéro{{separateur}}contenu{{separateur}}somme

- le numéro donne la place du paquet dans le message, de 0 à 999
- le contenu est un bout du texte, il peut être vide
- la somme sert à vérifier que le contenu n'a pas été abîmé

Le texte n'utilise que des lettres sans accent, des chiffres, des espaces et des signes simples. Une ligne peut être très longue, et la dernière ne finit pas toujours par un retour à la ligne.

# Les paquets à jeter

Jette une ligne si :

- elle n'a pas exactement deux signes {{separateur}}
- le numéro ou la somme est vide, ou contient autre chose que des chiffres
- le numéro dépasse 999
- la somme est fausse

La bonne somme : additionne le code de chaque caractère du contenu, tel que tu l'as reçu, puis garde le reste de la division par {{modulo}}. Un contenu vide a donc pour somme 0.

# Remettre le message en entier

1. Si un numéro arrive plusieurs fois, garde le premier paquet valable.
2. Remets les paquets dans l'ordre des numéros, à partir de 0.
3. Dans un contenu, le signe {{repetition}} annonce une répétition : il est suivi d'un chiffre de 2 à 9, puis du caractère à répéter. Ainsi {{repetition}}4o devient oooo.
4. Si un numéro manque avant le dernier paquet valable, écris {{trou}} à sa place.
5. Affiche tout à la suite, puis un retour à la ligne.

Si aucun paquet n'est valable, affiche le mot silence et termine avec le code 1. Dans tous les autres cas, le code est 0.

# Les règles

- un ou plusieurs fichiers .c dans ce dossier, avec une fonction main
- la bibliothèque standard du C suffit
- tout se compile avec cc -std=gnu17 -Wall -Wextra, sans aucun avertissement
- toute la mémoire prise est rendue

# Comment c'est vérifié

Écris tdf dans ce dossier. Le Testeur des fous compile ton projet, puis lui donne 200 messages tirés au hasard. Ils changent à chaque fois, et ton sujet n'est pas tout à fait le même que celui des autres : le seul moyen de réussir est un programme qui marche.

En cas d'erreur, il te montre le plus petit message qui pose problème et le garde dans dernier_cas.
