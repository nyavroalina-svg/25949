
#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "shell.h"

/* Глобальные переменные */
char *infile, *outfile, *appfile;
struct command cmds[MAXCMDS];
char bkgrnd;

int main(int argc, char *argv[])
{
    register int i;
    char line[1024];
    int ncmds;
    char prompt[50];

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

            /* Вывод аргументов команд */
            for (i = 0; i < ncmds; i++) {

                for (j = 0;
                     cmds[i].cmdargs[j] != NULL;
                     j++) {

                    fprintf(stderr,
                            "cmds[%d].cmdargs[%d] = %s\n",
                            i, j, cmds[i].cmdargs[j]);
                }

                fprintf(stderr,
                        "cmds[%d].cmdflag = %o\n",
                        i, cmds[i].cmdflag);
            }

            /* Вывод перенаправлений */
            if (infile)
                fprintf(stderr, "infile  = %s\n", infile);

            if (outfile)
                fprintf(stderr, "outfile = %s\n", outfile);

            if (appfile)
                fprintf(stderr, "appfile = %s\n", appfile);

            fprintf(stderr, "bkgrnd = %d\n", bkgrnd);
        }
#endif

        /* Выполнение команд */
        for (i = 0; i < ncmds; i++) {
            pid_t pid;
            pid_t result;
            int status;

            pid = fork();

            /* Ошибка создания процесса */
            if (pid < 0) {
                perror("fork");
                continue;
            }

            /* Дочерний процесс */
            if (pid == 0) {

                execvp(cmds[i].cmdargs[0],
                       cmds[i].cmdargs);

                perror(cmds[i].cmdargs[0]);
                _exit(127);
            }

            /* Родительский процесс ожидает завершения */
            do {
                result = waitpid(pid, &status, 0);
            } while (result == -1 && errno == EINTR);

            if (result == -1) {
                perror("waitpid");
                continue;
            }

            /* Проверка кода завершения */
            if (WIFEXITED(status)) {

                int exit_code = WEXITSTATUS(status);

                if (exit_code != 0) {
                    fprintf(stderr,
                            "Command exited with status %d\n",
                            exit_code);
                }
            }

            /* Проверка завершения сигналом */
            else if (WIFSIGNALED(status)) {

                fprintf(stderr,
                        "Command terminated by signal\n");
            }
        }

    } /* Конец главного цикла */

    return 0;
}

/* PLACE SIGNAL CODE HERE */
