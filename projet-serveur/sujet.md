# Refais un serveur web

Quand tu ouvres une page, ton navigateur envoie quelques lignes de texte. Un serveur les lit et répond avec d'autres lignes de texte. C'est tout le secret du web.

Écris ce serveur. Il ne passe pas encore par le réseau : il lit les demandes sur l'entrée standard et écrit les réponses sur la sortie standard. Prends le langage que tu veux.

# Ce que tu reçois

D'abord le site, une ligne par page ou par renvoi, puis une ligne avec trois tirets :

    page /{{accueil}} text/html <h1>Bonjour</h1>
    page /docs/plan.txt text/plain Le plan du site
    renvoi /ancien /docs/plan.txt
    ---

- page : le chemin, le type, puis le contenu jusqu'à la fin de la ligne. Il peut être vide.
- renvoi : l'ancien chemin, puis le nouveau

Ensuite les demandes, les unes à la suite des autres, jusqu'à la fin :

    GET /docs/plan.txt HTTP/1.1
    Host: localhost
    
Une demande, c'est une première ligne (la méthode, le chemin, la version), des en-têtes « Nom: valeur », puis une ligne vide.

- Le nom d'un en-tête s'écrit en majuscules ou en minuscules, c'est pareil. Les espaces autour de la valeur ne comptent pas.
- Si l'en-tête Content-Length est là, un corps suit la ligne vide. Il fait exactement ce nombre d'octets. Saute-le : il ne te sert à rien, et il peut ressembler à une demande.
- Des lignes vides peuvent traîner avant une demande. Ignore-les.

# Ce que tu réponds

    HTTP/1.1 200 OK
    Server: {{serveur}}
    Content-Type: text/plain
    Content-Length: 15
    
    Le plan du site

Une réponse contient, dans cet ordre :

1. HTTP/1.1, le code et son nom
2. Server: {{serveur}}
3. Content-Type: le type du contenu, sauf pour un renvoi
4. Location: le nouveau chemin, seulement pour un renvoi
5. Allow: GET, HEAD, seulement avec le code 405
6. Connection: close, seulement si tu fermes la connexion après cette réponse
7. Content-Length: le nombre d'octets du contenu. Attention, « é » prend deux octets.
8. une ligne vide
9. le contenu, puis un retour à la ligne. Si le contenu est vide, n'écris rien de plus.

# Quel code répondre

Vérifie dans cet ordre, et arrête-toi au premier qui convient.

- 400 Bad Request, contenu « requete invalide » : la première ligne n'a pas exactement trois morceaux séparés par un seul espace, la version n'est ni HTTP/1.0 ni HTTP/1.1, le chemin ne commence pas par /, l'en-tête Host manque en HTTP/1.1, ou un signe % du chemin n'est pas suivi de deux chiffres hexadécimaux
- 405 Method Not Allowed, contenu « methode refusee » : la méthode n'est ni GET ni HEAD
- 403 Forbidden, contenu « interdit » : un des morceaux du chemin, entre deux /, est exactement « .. »
- {{renvoi}} : le chemin est un renvoi. Le contenu est vide. Le nom du code est Moved Permanently pour 301, Found pour 302, Temporary Redirect pour 307, Permanent Redirect pour 308.
- 200 OK : la page existe
- 404 Not Found, contenu « {{absent}} » : tout le reste

Les contenus des erreurs ont le type text/plain.

# Lire le chemin

1. Coupe tout ce qui suit le premier ?. C'est une question posée à la page, ton serveur n'en tient pas compte.
2. Remplace chaque %XX par l'octet qui a ce numéro. Ainsi %70lan.txt devient plan.txt, et %2e%2e devient « .. ».
3. Un chemin qui finit par / désigne la page {{accueil}} de ce dossier.

# HEAD et la fermeture

- HEAD répond exactement comme GET, sans le contenu. Content-Length garde la même valeur. Seul le code 400 envoie toujours son contenu.
- Ferme la connexion après un code 400, après une demande en HTTP/1.0, ou si l'en-tête Connection vaut close, en majuscules ou en minuscules. Une fois fermée, ignore tout ce qui suit.

Le code de retour de ton programme est toujours 0.

# Comment c'est vérifié

Écris tdf dans ce dossier. Le Testeur des fous donne à ton programme 100 séries de demandes tirées au hasard. Elles changent à chaque fois, et ton sujet n'est pas tout à fait le même que celui des autres.

Un seul programme dans ce dossier : du C, ou programme.py, programme.js, programme.sh.

# Pour aller plus loin

Quand tout est vert, branche ton programme sur le vrai réseau : ouvre un port, lis les demandes, renvoie les réponses. Ton navigateur affichera ton site. Une seule différence : sur le réseau, chaque ligne finit par les deux caractères \r\n.
