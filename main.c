/*
 * Mini Shell - Operatsion tizimlar fanidan 4-topshiriq
 * POSIX jarayon boshqaruvi: fork(), execvp(), waitpid()
 *
 * Muhim: Ushbu variant MSYS2 MSYS muhitida yig'iladi va ishlaydi.
 * UCRT64/MINGW64 kompilyatorlari native Windows muhitidir va
 * POSIX fork()/execvp()/waitpid() funksiyalarini bermaydi.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define INPUT_SIZE 1024
#define MAX_ARGS 64

static void print_help(void) {
    puts("\nMini Shell buyruqlari:");
    puts("  help        - yordam");
    puts("  cd [papka]  - joriy katalogni o'zgartirish");
    puts("  pwd         - joriy katalogni ko'rsatish");
    puts("  exit        - dasturdan chiqish");
    puts("\nBoshqa buyruqlar PATH orqali ishga tushiriladi.");
    puts("Misollar: ls, ls -la, date, whoami, gcc --version\n");
}

static int split_line(char *line, char *args[]) {
    int argc = 0;
    char *src = line;
    char *dst = line;
    int in_single = 0;
    int in_double = 0;

    while (*src) {
        while (*src == ' ' || *src == '\t' || *src == '\n') {
            src++;
        }
        if (*src == '\0') {
            break;
        }
        if (argc >= MAX_ARGS - 1) {
            fprintf(stderr, "Xatolik: argumentlar soni juda ko'p.\n");
            return -1;
        }

        args[argc++] = dst;

        while (*src) {
            if (*src == '\'' && !in_double) {
                in_single = !in_single;
                src++;
            } else if (*src == '"' && !in_single) {
                in_double = !in_double;
                src++;
            } else if ((*src == ' ' || *src == '\t' || *src == '\n')
                       && !in_single && !in_double) {
                src++;
                break;
            } else {
                *dst++ = *src++;
            }
        }
        *dst++ = '\0';
    }

    if (in_single || in_double) {
        fprintf(stderr, "Xatolik: qo'shtirnoq yopilmagan.\n");
        return -1;
    }

    args[argc] = NULL;
    return argc;
}

static void run_external(char *args[]) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return;
    }

    if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        _exit(127);
    }

    int status;
    pid_t result;
    do {
        result = waitpid(pid, &status, 0);
    } while (result < 0 && errno == EINTR);

    if (result < 0) {
        perror("waitpid");
    } else if (WIFEXITED(status)) {
        printf("[Mini Shell] Jarayon tugadi. Chiqish kodi: %d\n",
               WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("[Mini Shell] Jarayon signal bilan yakunlandi: %d\n",
               WTERMSIG(status));
    }
}

int main(void) {
    char line[INPUT_SIZE];

    puts("======================================");
    puts("             MINI SHELL");
    puts("    fork() + execvp() + waitpid()");
    puts("======================================");
    puts("Yordam uchun 'help', chiqish uchun 'exit' yozing.\n");

    while (1) {
        char cwd[INPUT_SIZE];

        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("mini-shell:%s$ ", cwd);
        } else {
            printf("mini-shell$ ");
        }
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            putchar('\n');
            break;
        }

        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Juda uzun qatorning qolgan qismini tozalash. */
            }
            fprintf(stderr, "Xatolik: buyruq %d belgidan oshmasligi kerak.\n",
                    INPUT_SIZE - 1);
            continue;
        }

        char *args[MAX_ARGS];
        int argc = split_line(line, args);

        if (argc <= 0) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            puts("Mini Shell yakunlandi.");
            break;
        } else if (strcmp(args[0], "help") == 0) {
            print_help();
        } else if (strcmp(args[0], "cd") == 0) {
            const char *target = (argc > 1) ? args[1] : getenv("HOME");
            if (target == NULL) {
                target = "/";
            }
            if (chdir(target) != 0) {
                perror("cd");
            }
        } else if (strcmp(args[0], "pwd") == 0) {
            if (getcwd(cwd, sizeof(cwd)) != NULL) {
                puts(cwd);
            } else {
                perror("pwd");
            }
        } else {
            run_external(args);
        }
    }

    return 0;
}
