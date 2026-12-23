# Rebuild a terminal

Write a terminal that has its own folders and its own files. Nothing is written on your disk: everything lives in the memory of your program, and everything disappears at the end.

Use the language you want.

# What you receive

Your program reads one command per line on standard input, up to the end:

    mkdir photos
    cd photos
    echo le phare de nuit > liste.txt
    ls

At the start there are two folders: the root / and {{maison}}, which is empty. You start in {{maison}}.

# Splitting a line

- Words are separated by one or more spaces. An empty line does nothing.
- The sign {{guillemet}} opens and closes a group. Inside a group, spaces and the > sign are ordinary characters.
- A group can touch other characters: mes{{guillemet}} notes{{guillemet}} gives the single word "mes notes". An empty group, {{guillemet}}{{guillemet}}, gives an empty word.
- Outside a group, > and >> are always separate signs, even when they touch a word.

Every open group is closed, and each command has the right number of words.

# Reading a path

A path that starts with / starts from the root. The others start from the folder you are in. You move forward piece by piece, between the /:

- "." stays in place, ".." goes up one folder. Going up from the root leaves you at the root.
- several / in a row count as one
- if a piece does not exist, or if you have to go through a file, it is "introuvable"

Names only use letters without accents, digits, spaces and simple signs.

# The commands

- pwd: prints the path of the folder you are in
- cd PATH: goes to that folder. cd alone goes back to {{maison}}.
- ls or ls PATH: prints what the folder contains, one name per line, in the order of character codes (upper case before lower case). A folder is followed by the sign {{marque}}.
- mkdir PATH: creates a folder. The one that must contain it already exists, otherwise it is "introuvable".
- echo WORDS: prints the words separated by one single space, then a new line
- cat PATH: prints the content of a file
- rm PATH: removes a file, or an empty folder
- mv A B: if B is a folder that exists, moves A inside and keeps its name. Otherwise, A becomes B.
- find WORD: prints the full path of everything located under the folder you are in, at any depth, whose name contains WORD. Sort these paths in the order of character codes.

# Writing to a file

echo and cat can end with > PATH or >> PATH. Instead of being printed, the text goes into the file.

- > replaces all the content, >> adds at the end. The file is created if it does not exist.
- Read first, write after: cat a > a changes nothing.
- If cat fails, the destination file is not touched.

# The errors

A command that fails changes nothing and prints one single line, in French:

    {{erreur}} : introuvable : photos/vide.txt

The last piece is the word as you received it, without the group signs. Check in the order of the list.

- introuvable (not found): the path leads to nothing, or the folder that must contain the new name does not exist
- pas un dossier (not a folder): cd or ls on a file
- pas un fichier (not a file): cat on a folder, or > and >> to a folder
- existe deja (already exists): mkdir to a name already taken
- interdit (forbidden): rm on the folder you are in, or on a folder that contains it
- pas vide (not empty): rm on a folder that contains something
- commande inconnue (unknown command): the first word is not a command. Print that word.

For mv, check in this order: A introuvable, A interdit (you are inside), B introuvable, B interdit (the destination is A itself, or is inside A), B existe deja.

The folder {{maison}} is never removed or moved by a command that succeeds. mkdir, rm, mv and destination files never receive a path that ends with /, "." or "..".

# At the end

The exit code is 0 if every command succeeded, 1 if at least one failed.

# How it is checked

Type tdf in this folder. Le Testeur des fous gives your program 100 random series of commands. They change every time, and your subject is not quite the same as the others.

One single program in this folder: C, or programme.py, programme.js, programme.sh.
