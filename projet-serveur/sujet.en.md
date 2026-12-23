# Rebuild a web server

When you open a page, your browser sends a few lines of text. A server reads them and answers with other lines of text. That is the whole secret of the web.

Write that server. It does not use the network yet: it reads the requests on standard input and writes the answers on standard output. Use the language you want.

# What you receive

First the site, one line per page or per redirect, then a line with three dashes:

    page /{{accueil}} text/html <h1>Bonjour</h1>
    page /docs/plan.txt text/plain Le plan du site
    renvoi /ancien /docs/plan.txt
    ---

- page: the path, the type, then the content up to the end of the line. It can be empty.
- renvoi (redirect): the old path, then the new one

Then the requests, one after the other, up to the end:

    GET /docs/plan.txt HTTP/1.1
    Host: localhost
    
A request is a first line (the method, the path, the version), some "Name: value" headers, then an empty line.

- The name of a header can use upper or lower case, it is the same. Spaces around the value do not count.
- If the Content-Length header is there, a body follows the empty line. It is exactly that number of bytes. Skip it: you do not need it, and it can look like a request.
- Empty lines can appear before a request. Ignore them.

# What you answer

    HTTP/1.1 200 OK
    Server: {{serveur}}
    Content-Type: text/plain
    Content-Length: 15
    
    Le plan du site

An answer contains, in this order:

1. HTTP/1.1, the code and its name
2. Server: {{serveur}}
3. Content-Type: the type of the content, except for a redirect
4. Location: the new path, only for a redirect
5. Allow: GET, HEAD, only with code 405
6. Connection: close, only if you close the connection after this answer
7. Content-Length: the number of bytes of the content. Careful, "é" takes two bytes.
8. an empty line
9. the content, then a new line. If the content is empty, write nothing more.

# Which code to answer

Check in this order, and stop at the first one that fits.

- 400 Bad Request, content "requete invalide": the first line does not have exactly three parts separated by one single space, the version is neither HTTP/1.0 nor HTTP/1.1, the path does not start with /, the Host header is missing in HTTP/1.1, or a % sign in the path is not followed by two hexadecimal digits
- 405 Method Not Allowed, content "methode refusee": the method is neither GET nor HEAD
- 403 Forbidden, content "interdit": one of the parts of the path, between two /, is exactly ".."
- {{renvoi}}: the path is a redirect. The content is empty. The name of the code is Moved Permanently for 301, Found for 302, Temporary Redirect for 307, Permanent Redirect for 308.
- 200 OK: the page exists
- 404 Not Found, content "{{absent}}": everything else

The contents of the errors have the type text/plain.

# Reading the path

1. Cut everything after the first ?. It is a question asked to the page, your server ignores it.
2. Replace each %XX with the byte that has this number. So %70lan.txt becomes plan.txt, and %2e%2e becomes "..".
3. A path that ends with / means the page {{accueil}} of that folder.

# HEAD and closing

- HEAD answers exactly like GET, without the content. Content-Length keeps the same value. Only code 400 always sends its content.
- Close the connection after a code 400, after a request in HTTP/1.0, or if the Connection header is close, in upper or lower case. Once closed, ignore everything that follows.

The exit code of your program is always 0.

# How it is checked

Type tdf in this folder. Le Testeur des fous gives your program 100 random series of requests. They change every time, and your subject is not quite the same as the others.

One single program in this folder: C, or programme.py, programme.js, programme.sh.

# To go further

When everything is green, plug your program into the real network: open a port, read the requests, send the answers back. Your browser will show your site. Only one difference: on the network, each line ends with the two characters \r\n.
