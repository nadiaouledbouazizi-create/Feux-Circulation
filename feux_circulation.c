#include <stdio.h>
#include <stdlib.h>

typedef enum {
    VERT,
    ORANGE,
    ROUGE,
    NUIT
} EtatFeu;

void afficher_etat(EtatFeu etat, int pieton_demande) {
    printf("\n--- ETAT DU CARREFOUR ---\n");
    if (etat == VERT) {
        printf("Voitures : VERT (Passage autorise)\n");
        printf("Pietons  : ROUGE (Attendre)\n");
    } else if (etat == ORANGE) {
        printf("Voitures : ORANGE (Ralentir / Preparer l'arret)\n");
        printf("Pietons  : ROUGE (Attendre)\n");
    } else if (etat == ROUGE) {
        printf("Voitures : ROUGE (Arret obligatoire)\n");
        if (pieton_demande) {
            printf("Pietons  : VERT (Traversee autorisee !)\n");
        } else {
            printf("Pietons  : ROUGE\n");
        }
    } else if (etat == NUIT) {
        printf("MODE NUIT : Feu ORANGE clignotant (Prudence)\n");
        printf("Pietons  : ROUGE clignotant\n");
    }
}

EtatFeu transition_suivante(EtatFeu etat_actuel, int *pieton_demande) {
    if (etat_actuel == NUIT) {
        *pieton_demande = 0;
        return VERT;
    } else if (etat_actuel == VERT) {
        return ORANGE;
    } else if (etat_actuel == ORANGE) {
        return ROUGE;
    } else {
        *pieton_demande = 0;
        return VERT;
    }
}

int main(void) {
    EtatFeu etat_actuel = VERT;
    int pieton_demande = 0;
    int choix;

    while (1) {
        printf("\n=== FEUX DE CIRCULATION (MACHINE A ETATS - C) ===\n");
        printf("1. Afficher l'etat actuel\n");
        printf("2. Passer a l'etat suivant (Transition)\n");
        printf("3. Appuyer sur le bouton pieton\n");
        printf("4. Activer / Desactiver le Mode Nuit\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n');
            printf("Choix invalide.\n");
            continue;
        }

        if (choix == 0) {
            printf("Fin du programme.\n");
            break;
        } else if (choix == 1) {
            afficher_etat(etat_actuel, pieton_demande);
        } else if (choix == 2) {
            etat_actuel = transition_suivante(etat_actuel, &pieton_demande);
            afficher_etat(etat_actuel, pieton_demande);
        } else if (choix == 3) {
            pieton_demande = 1;
            printf("Bouton pieton active ! Priorite pieton au prochain ROUGE.\n");
        } else if (choix == 4) {
            if (etat_actuel == NUIT) {
                etat_actuel = VERT;
                printf("Mode nuit desactive -> Retour a VERT.\n");
            } else {
                etat_actuel = NUIT;
                pieton_demande = 0;
                printf("Mode nuit active.\n");
            }
            afficher_etat(etat_actuel, pieton_demande);
        } else {
            printf("Choix invalide, reessayez.\n");
        }
    }

    return 0;
}