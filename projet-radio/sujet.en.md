# The scrambled radio

An old radio picks up a message. It arrives in pieces: packets out of order, some of them twice, some damaged, others that never arrived.

Write in C the program that puts the whole message back together.

# What you receive

Your program reads standard input to the end. There is one packet per line:

    number{{separateur}}content{{separateur}}sum

- the number gives the position of the packet in the message, from 0 to 999
- the content is a piece of the text, it can be empty
- the sum is used to check that the content was not damaged

The text uses only letters without accents, digits, spaces and simple signs. A line can be very long, and the last one does not always end with a line break.

# Packets to throw away

Throw a line away if:

- it does not have exactly two {{separateur}} signs
- the number or the sum is empty, or contains anything other than digits
- the number is greater than 999
- the sum is wrong

The right sum: add up the code of each character of the content, just as you received it, then keep the remainder of the division by {{modulo}}. An empty content therefore has the sum 0.

# Putting the message back together

1. If a number arrives several times, keep the first valid packet.
2. Put the packets in the order of their numbers, starting from 0.
3. In a content, the sign {{repetition}} announces a repetition: it is followed by a digit from 2 to 9, then by the character to repeat. So {{repetition}}4o becomes oooo.
4. If a number is missing before the last valid packet, write {{trou}} in its place.
5. Print everything on one line, then a line break.

If no packet is valid, print the word silence and end with the code 1. In all other cases, the code is 0.

# The rules

- one or more .c files in this folder, with a main function
- the C standard library is enough
- everything compiles with cc -std=gnu17 -Wall -Wextra, without any warning
- all the memory taken is given back

# How it is checked

Type tdf in this folder. Le Testeur des fous compiles your project, then gives it 200 messages drawn at random. They change every time, and your subject is not quite the same as the others: the only way to succeed is a program that works.

When something is wrong, it shows you the smallest message that causes a problem and keeps it in dernier_cas.
