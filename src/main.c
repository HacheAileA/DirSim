#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "../include/command.h"
#include "../include/macros.h"
#include "../include/noeud.h"

#define GESTION_ERREURS 1

FILE *open_file(const char *file) {
    FILE *res = NULL;

    if (file == NULL) {
        return NULL;
    }

    res = fopen(file, "r");
    if (res == NULL) {
        printf(ROUGE "ERREUR :  Impossible d'ouvrir le fichier %s\n" RESET, file);
        return NULL;
    }

    return res;
}

void close_file(FILE *file) {
    if (file != NULL) {
        fclose(file);
    }
}

int main(int argc, char *files[]) {
    FILE *file = open_file(argc > 1 ? files[1] : NULL);
    int erreur = 0;

    dirs_init();

    char *cmd = malloc(MAX_LIGNE_SIZE * sizeof(char));
    if (cmd == NULL) {
        return 1;
    }

    FILE *mode = NULL;
    if (file == NULL) {
        printf(JAUNE MODE_TERMINAL RESET);
        printf(GRAS "\nBienvenue !" RESET " Tapez '" GRAS "help" RESET "' pour afficher la liste des commandes.\n");
        mode = stdin;
    } else {
        printf(JAUNE MODE_FICHIER RESET);
        mode = file;
    }

    while (true) {
        if (mode == stdin) {
            printf("\n~ $ ");
        }

        if (fgets(cmd, MAX_LIGNE_SIZE, mode) == NULL) {
            if (mode == file) {
                printf(GRAS "\nTOUTES LES INSTRUCTIONS DU FICHIER ONT ÉTÉ EXÉCUTÉ\n" RESET);
                printf(JAUNE MODE_TERMINAL RESET);
                mode = stdin;
                continue;
            } else {
                break;
            }
        }

        int resultat = dirs_execute(cmd);
        if (resultat == -1) {
            break;
        }
        if (resultat != 0) {
            erreur = resultat;
        }
        if (!GESTION_ERREURS && erreur != 0) {
            break;
        }
    }

    free(cmd);
    clearNoeud(&racine);
    close_file(file);

    return erreur;
}
