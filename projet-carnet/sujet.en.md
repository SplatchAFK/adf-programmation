# The logbook

A logbook keeps everything: what you did, saw and understood. Yours fits in a small program, and it finds a note with a single search.

Write it in Python, in a file called programme.py. It is the ideal project to really use the language: lists, dictionaries, sorting and dates.

# What you receive

Your program reads one command per line on standard input, until the end:

    jour 2026-03-14
    noter vu un phare au loin {{marque}}mer
    noter repare la radio {{marque}}bord {{marque}}radio
    chercher phare

The first word is the command, the rest of the line goes with it. Words are separated by a single space, and the text has no accents. Ignore empty lines. The commands and the answers stay in French, as written here.

# Writing

- noter TEXT: keeps a note, with the current date. Print note and its number. The first one gets number {{premier}}, then add 1 each time. A number is never used twice. Without text, print rien a noter.
- jour YYYY-MM-DD: changes the current date. Prints nothing. If this date does not exist in the calendar, print date impossible and keep the old one.
- effacer NUMBER: removes the note, and prints effacee and the number. If no note has this number, print inconnue and what you received.

Before the first jour command, the date is 2026-01-01.

# Finding

- chercher WORD WORD...: shows the notes that contain all the words, anywhere in the text, ignoring upper and lower case. There is always at least one word.

One line per note, with its text exactly as written:

    {{premier}} {{barre}} 2026-03-14 {{barre}} vu un phare au loin {{marque}}mer

Order them like this:

1. first the ones where the words appear the most times, adding up all the words
2. if equal, the latest date first
3. if still equal, the highest number first

Show {{maximum}} notes at most. If there are more, add a line with encore and how many are left. If you find none, print rien trouve.

Inside one note, count without overlapping: "ana" is in "anana" only once.

# Sorting out

A tag is a word that starts with {{marque}}, with at least one character after it. Upper case does not matter: always write it in lower case.

- etiquettes: one line per tag, with its name, a space, and the number of notes that carry it. The most used first, then in the order of the character codes. A note that repeats a tag counts once. If there is none, print aucune etiquette.
- resume: one line per month that has notes, from the oldest to the latest: 2026-03, a space, the number of notes. If the logbook is empty, print carnet vide.

# Going back

- annuler: undoes the last noter or the last effacer that worked, and prints annule. You can undo several times in a row, up to the beginning. An erased note comes back with its number and its date. If there is nothing left to undo, print rien a annuler.

The jour command cannot be undone.

For any other word, print je ne comprends pas, then this word.

# How it is checked

Type tdf in this folder. The Testeur des fous gives your program 100 random logbooks. They change every time, and your subject is not quite the same as anyone else's. The return code is always 0.

One single program in this folder. If you prefer another language, it also accepts C, programme.js or programme.sh.

# To really use it

Once your project is complete, make it your own tool: keep the notes in a file, with the json module, and read it again at start-up. The Testeur does not check it, this is your logbook.
