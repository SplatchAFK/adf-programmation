# Rebuild Git

Git keeps every version of your work. Write your own Git, a small one: it saves, it compares, it creates branches and it merges them. Everything lives in the memory of your program.

Use the language you want.

# What you receive

Your program reads one command per line on standard input, up to the end:

    ecrire plan.txt trois maisons
    add plan.txt
    commit premier plan
    log

Words are separated by one single space. A file name or a branch name never contains a space. The content of a file and the message of a commit go up to the end of the line.

# Three places

All of Git fits in three places. At the start, they are empty.

- the folder: the files as they are now
- the staging area: what will go in the next commit
- the history: the commits, which never change again

You start on the branch {{branche}}, which has no commit yet. A branch is just a name put on a commit.

# Changing the folder

- ecrire FILE CONTENT (write): the file now contains this text. Prints nothing.
- effacer FILE (erase): the file, which always exists, leaves the folder. Prints nothing.

# Saving

- add FILE: copies the state of the file, from the folder to the staging area. If it is no longer in the folder, it leaves the staging area too. If it is in neither, print inconnu FILE.
- commit MESSAGE: if the staging area is identical to the last commit of the branch, print rien a enregistrer. Otherwise, create a commit with the whole staging area, move the branch onto it and print:

    [{{branche}} 0a1b2c3d] premier plan

Before the first commit, compare with an empty commit.

# The number of a commit

As in the real Git, the number is computed from the content. First write this text, line by line, each line ending with a new line:

    parent 0a1b2c3d
    message deuxieme plan
    notes.txt=le toit est bleu
    plan.txt=quatre maisons

- one parent line per parent. The first commit has none, a merge has two.
- the files in the order of character codes

Then start from {{depart}}. For each byte of the text, multiply by {{facteur}}, add the byte, and keep the remainder of the division by 4294967296. Print the result in hexadecimal, in lower case, on 8 characters.

# Looking

- log: from the last commit of the branch to the very first, one line per commit: its number, a space, its message. For a merge, go on with the first parent. Without any commit, print aucun commit.
- status: print branche and the name of the branch, then the differences. If there are none, print rien a signaler.

For each file known by the last commit or the staging area, in the order of names, status prints two signs, a space and the name. Do not print the line if both signs are spaces.

- first sign, the staging area compared with the commit: A added, M modified, D gone, otherwise a space
- second sign, the folder compared with the staging area: M modified, D gone, otherwise a space. If the file is not in the staging area, it is a space.

Then, for each file of the folder missing from the staging area, in the order of names, a line with ??, a space and the name. So the same file can come out twice.

    branche {{branche}}
    M  notes.txt
     D plan.txt
    ?? photo.txt

# The branches

- branch: one line per branch, in the order of names: * name for the one you are on, two spaces and the name for the others
- branch NAME: creates a branch on the current commit, without going to it. Prints nothing. If it exists, print existe deja NAME.
- switch NAME: goes to that branch. The folder and the staging area become exactly its commit. Prints sur NAME.
- merge NAME: brings the work of the other branch into yours

Before the first commit, branch prints aucun commit and does nothing. switch and merge only come after.

switch and merge check in this order:

1. the branch does not exist: inconnu NAME
2. switch to the branch you are already on: deja sur NAME
3. status is not empty: enregistre d'abord

# Merging

1. If the commit of the other branch is yours, or one of its ancestors, print deja a jour.
2. If your commit is an ancestor of the other, your branch moves onto it, and so do the folder and the staging area. Print avance vers, then the number.
3. Otherwise, look for the base: among the common ancestors of the two commits, the one created last.

With the base, look at each file in the order of names. A missing file counts as a content of its own.

- both branches have the same thing: keep it
- only one changed since the base: keep the change
- both changed in different ways: it is a conflict. Print conflit FILE.

If there is at least one conflict, nothing changes. Otherwise, create a commit with the result, the message merge NAME and two parents: yours, then the other. Print the same line as commit. The folder and the staging area become that commit.

# How it is checked

Type tdf in this folder. Le Testeur des fous gives your program 100 random stories. They change every time, and your subject is not quite the same as the others. Two commits never have the same number, and the exit code is always 0.

One single program in this folder: C, or programme.py, programme.js, programme.sh.
