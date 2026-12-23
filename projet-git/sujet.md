# Refais Git

Git garde toutes les versions de ton travail. Écris ton propre Git, en petit : il enregistre, il compare, il crée des branches et il les fusionne. Tout vit dans la mémoire de ton programme.

Prends le langage que tu veux.

# Ce que tu reçois

Ton programme lit une commande par ligne sur l'entrée standard, jusqu'à la fin :

    ecrire plan.txt trois maisons
    add plan.txt
    commit premier plan
    log

Les mots sont séparés par un seul espace. Un nom de fichier ou de branche ne contient jamais d'espace. Le contenu d'un fichier et le message d'un commit vont jusqu'à la fin de la ligne.

# Trois endroits

Tout Git tient dans trois endroits. Au départ, ils sont vides.

- le dossier : les fichiers tels qu'ils sont maintenant
- la préparation : ce qui partira dans le prochain commit
- l'historique : les commits, qui ne changent plus jamais

Tu commences sur la branche {{branche}}, qui n'a encore aucun commit. Une branche est juste un nom posé sur un commit.

# Changer le dossier

- ecrire FICHIER CONTENU : le fichier contient maintenant ce texte. N'affiche rien.
- effacer FICHIER : le fichier, qui existe toujours, quitte le dossier. N'affiche rien.

# Enregistrer

- add FICHIER : copie l'état du fichier, du dossier vers la préparation. S'il n'est plus dans le dossier, il quitte aussi la préparation. S'il n'est ni dans l'un ni dans l'autre, affiche inconnu FICHIER.
- commit MESSAGE : si la préparation est identique au dernier commit de la branche, affiche rien a enregistrer. Sinon, crée un commit avec toute la préparation, avance la branche dessus et affiche :

    [{{branche}} 0a1b2c3d] premier plan

Avant le premier commit, on compare avec un commit vide.

# Le numéro d'un commit

Comme dans le vrai Git, le numéro se calcule à partir du contenu. Écris d'abord ce texte, ligne par ligne, chaque ligne finie par un retour à la ligne :

    parent 0a1b2c3d
    message deuxieme plan
    notes.txt=le toit est bleu
    plan.txt=quatre maisons

- une ligne parent par parent. Le premier commit n'en a pas, une fusion en a deux.
- les fichiers dans l'ordre des codes des caractères

Puis pars de {{depart}}. Pour chaque octet du texte, multiplie par {{facteur}}, ajoute l'octet, et garde le reste de la division par 4294967296. Affiche le résultat en hexadécimal, en minuscules, sur 8 caractères.

# Regarder

- log : du dernier commit de la branche au tout premier, une ligne par commit : son numéro, un espace, son message. Pour une fusion, continue avec le premier parent. Sans aucun commit, affiche aucun commit.
- status : affiche branche et le nom de la branche, puis les différences. S'il n'y en a pas, affiche rien a signaler.

Pour chaque fichier connu du dernier commit ou de la préparation, dans l'ordre des noms, status affiche deux signes, un espace et le nom. N'affiche pas la ligne si les deux signes sont des espaces.

- premier signe, la préparation comparée au commit : A ajouté, M modifié, D disparu, sinon un espace
- deuxième signe, le dossier comparé à la préparation : M modifié, D disparu, sinon un espace. Si le fichier n'est pas dans la préparation, c'est un espace.

Ensuite, pour chaque fichier du dossier absent de la préparation, dans l'ordre des noms, une ligne avec ??, un espace et le nom. Un même fichier peut donc sortir deux fois.

    branche {{branche}}
    M  notes.txt
     D plan.txt
    ?? photo.txt

# Les branches

- branch : une ligne par branche, dans l'ordre des noms : * nom pour celle où tu es, deux espaces et le nom pour les autres
- branch NOM : crée une branche sur le commit actuel, sans y aller. N'affiche rien. Si elle existe, affiche existe deja NOM.
- switch NOM : va sur cette branche. Le dossier et la préparation deviennent exactement son commit. Affiche sur NOM.
- merge NOM : apporte dans ta branche le travail de l'autre

Avant le premier commit, branch affiche aucun commit et ne fait rien. switch et merge n'arrivent qu'après.

switch et merge vérifient dans cet ordre :

1. la branche n'existe pas : inconnu NOM
2. switch vers la branche où tu es déjà : deja sur NOM
3. status n'est pas vide : enregistre d'abord

# Fusionner

1. Si le commit de l'autre branche est le tien, ou un de ses ancêtres, affiche deja a jour.
2. Si ton commit est un ancêtre de l'autre, ta branche avance dessus, le dossier et la préparation aussi. Affiche avance vers, puis le numéro.
3. Sinon, cherche la base : parmi les ancêtres communs aux deux commits, celui qui a été créé en dernier.

Avec la base, regarde chaque fichier dans l'ordre des noms. Un fichier absent compte comme un contenu à part.

- les deux branches ont la même chose : garde-la
- une seule a changé depuis la base : garde le changement
- les deux ont changé autrement : c'est un conflit. Affiche conflit FICHIER.

S'il y a au moins un conflit, rien ne change. Sinon, crée un commit avec le résultat, le message merge NOM et deux parents : le tien, puis l'autre. Affiche la même ligne que commit. Le dossier et la préparation deviennent ce commit.

# Comment c'est vérifié

Écris tdf dans ce dossier. Le Testeur des fous donne à ton programme 100 histoires tirées au hasard. Elles changent à chaque fois, et ton sujet n'est pas tout à fait le même que celui des autres. Deux commits n'ont jamais le même numéro, et le code de retour est toujours 0.

Un seul programme dans ce dossier : du C, ou programme.py, programme.js, programme.sh.
