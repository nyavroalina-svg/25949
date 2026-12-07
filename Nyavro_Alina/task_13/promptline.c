#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "shell.h"


int promptline(char *prompt, char *line, int sizline)
{
    int n = 0;
    int r;

    write(1, prompt, strlen(prompt));

    while (n < sizline - 1) {
        r = read(0, line + n, sizline - n - 1);

        if (r <= 0) {
            if (r == 0)
                return n;

            perror("read");
            return -1;
        }

        n += r;
        line[n] = '\0';

        if (n >= 2 &&
            line[n-2] == '\\' &&
            line[n-1] == '\n') {

            line[n-2] = ' ';
            line[n-1] = ' ';
            continue;
        }

        return n;
    }

    line[n] = '\0';
    return n;
}
