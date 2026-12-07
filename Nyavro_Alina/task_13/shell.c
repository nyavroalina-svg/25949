#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include "shell.h"

char *infile, *outfile, *appfile;
struct command cmds[MAXCMDS];
char bkgrnd;

int main(int argc, char *argv[])
{
    register int i;
    char line[1024];      /*  allow large command lines  */
    int ncmds;
    char prompt[50];      /* shell prompt */

    /* PLACE SIGNAL CODE HERE */

    sprintf(prompt, "[%s] ", argv[0]);

    while (promptline(prompt, line, sizeof(line)) > 0) {    /* until eof  */
        if ((ncmds = parseline(line)) <= 0)
            continue;   /* read next line */
#ifdef DEBUG
        {
            int i, j;
            for (i = 0; i < ncmds; i++) {
                for (j = 0; cmds[i].cmdargs[j] != (char *) NULL; j++)
                    fprintf(stderr, "cmds[%d].cmdargs[%d] = %s\n",
                            i, j, cmds[i].cmdargs[j]);
                fprintf(stderr, "cmds[%d].cmdflag = %o\n", i,
                        cmds[i].cmdflag);
            }
        }
#endif

        for (i = 0; i < ncmds; i++) {
            pid_t pid;
            int status;

            /*  FORK AND EXECUTE  */
            pid = fork();

            if (pid < 0) {
                perror("fork");
                continue;
            } else if (pid == 0) {
                /* Дочерний процесс */
                execvp(cmds[i].cmdargs[0], cmds[i].cmdargs);
                /* Сюда попадаем только если execvp завершился неудачей */
                perror(cmds[i].cmdargs[0]);
                _exit(127);
            } else {
                /* Родительский процесс */
                if (waitpid(pid, &status, 0) == -1) {
                    perror("waitpid");
                } else {
                    if (WIFEXITED(status)) {
                        int exit_code = WEXITSTATUS(status);
                        if (exit_code != 0) {
                            fprintf(stderr, "Command exited with status %d\n", exit_code);
                        }
                    } else if (WIFSIGNALED(status)) {
                        fprintf(stderr, "Command terminated by signal\n");
                    }
                }
            }
        }

    }  /* close while */

    return 0;
}

/* PLACE SIGNAL CODE HERE */