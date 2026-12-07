
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "shell.h"

/* Глобальные переменные */
char *infile, *outfile, *appfile;
struct command cmds[MAXCMDS];
char bkgrnd;

int main(int argc, char *argv[])
{
    register int i;
    char line[1024];      /* Буфер командной строки */
    int ncmds;
    char prompt[50];      /* Приглашение shell */

    /* PLACE SIGNAL CODE HERE */

    /* Формирование приглашения */
    sprintf(prompt, "[%s] ", argv[0]);

    /* Главный цикл shell */
    while (promptline(prompt, line, sizeof(line)) > 0) {

        /* Разбор введённой строки */
        if ((ncmds = parseline(line)) <= 0)
            continue;

#ifdef DEBUG
        {
            int i, j;

            /* Вывод аргументов и флагов команд */
            for (i = 0; i < ncmds; i++) {

                for (j = 0;
                     cmds[i].cmdargs[j] != (char *) NULL;
                     j++) {

                    fprintf(stderr,
                            "cmds[%d].cmdargs[%d] = %s\n",
                            i, j, cmds[i].cmdargs[j]);
                }

                fprintf(stderr,
                        "cmds[%d].cmdflag = %o\n",
                        i, cmds[i].cmdflag);
            }

            /* Вывод параметров перенаправления */
            if (infile)
                fprintf(stderr, "infile  = %s\n", infile);

            if (outfile)
                fprintf(stderr, "outfile = %s\n", outfile);

            if (appfile)
                fprintf(stderr, "appfile = %s\n", appfile);

            /* Вывод режима выполнения */
            fprintf(stderr, "bkgrnd = %d\n", bkgrnd);
        }
#endif

        /* FORK AND EXECUTE */
        /* В задании №12 запуск процессов не реализуется */

    } /* Конец главного цикла */

    return 0;
}

/* PLACE SIGNAL CODE HERE */
