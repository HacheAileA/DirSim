#include <string.h>
#include <stdio.h>

#include "../include/command.h"
#include "../include/macros.h"
#include "../include/noeud.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#define DIRSIM_KEEPALIVE EMSCRIPTEN_KEEPALIVE
#else
#define DIRSIM_KEEPALIVE
#endif

static noeud *courant = &racine;

DIRSIM_KEEPALIVE void dirs_init(void) {
    clearNoeud(&racine);
    courant = &racine;
}

DIRSIM_KEEPALIVE int dirs_execute(const char *line) {
    char commande[MAX_LIGNE_SIZE];
    char *args[3] = {NULL, NULL, NULL};

    if (line == NULL) {
        return 0;
    }

    strncpy(commande, line, sizeof(commande) - 1);
    commande[sizeof(commande) - 1] = '\0';

    char *token = strtok(commande, " \t\r\n");
    int i = 0;
    while (token != NULL && i < 3) {
        args[i] = token;
        token = strtok(NULL, " \t\r\n");
        i++;
    }

    if (args[0] == NULL) {
        return 0;
    }

    if (strcmp(args[0], "help") == 0 && args[1] == NULL && args[2] == NULL) {
        help();
    } else if (strcmp(args[0], "mkdir") == 0 && args[1] != NULL && args[2] == NULL) {
        return mkdir(args[1], courant);
    } else if (strcmp(args[0], "touch") == 0 && args[1] != NULL && args[2] == NULL) {
        return touch(args[1], courant);
    } else if (strcmp(args[0], "ls") == 0 && args[2] == NULL) {
        if (args[1] != NULL) {
            return ls(chem_to_noeud(args[1], courant));
        }
        return ls(courant);
    } else if (strcmp(args[0], "print") == 0 && args[1] == NULL && args[2] == NULL) {
        print();
    } else if (strcmp(args[0], "pwd") == 0 && args[1] == NULL && args[2] == NULL) {
        pwd(courant);
    } else if (strcmp(args[0], "cd") == 0 && args[2] == NULL) {
        noeud *res = cd(args[1], courant);
        if (res != NULL) {
            courant = res;
        } else {
            return 1;
        }
    } else if (strcmp(args[0], "rm") == 0 && args[1] != NULL && args[2] == NULL) {
        return rm(args[1], courant);
    } else if (strcmp(args[0], "cp") == 0 && args[1] != NULL && args[2] != NULL) {
        return cp(args[1], args[2], courant);
    } else if (strcmp(args[0], "find") == 0 && args[1] != NULL) {
        if (args[2] == NULL) {
            if (est_option(args[1])) {
                find(&racine, args[1], "", "/");
            } else {
                find(&racine, "", args[1], "/");
            }
        } else {
            find(&racine, args[1], args[2], "/");
        }
    } else if (strcmp(args[0], "mv") == 0 && args[1] != NULL && args[2] != NULL) {
        return mv(args[1], args[2], courant);
    } else if (strcmp(args[0], "q") == 0) {
        return -1;
    } else {
        printf(ROUGE "Commande fausse\n" RESET);
    }

    return 0;
}
