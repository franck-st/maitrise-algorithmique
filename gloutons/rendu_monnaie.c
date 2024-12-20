#include <stdio.h>
#include <assert.h>

#define MAX_PIECES 10

/* Strategie gloutonne : plus grande piece possible d'abord (pieces
   triees decroissantes). Renvoie le nombre de pieces, -1 si impossible. */
int rendu_monnaie(const int pieces[], int n, int montant, int resultat[]) {
    int i = 0, reste = montant, count = 0;
    while (reste > 0 && i < n) {
        if (pieces[i] <= reste) {
            resultat[count] = pieces[i];
            count++;
            reste -= pieces[i];
        } else {
            i++;
        }
    }
    if (reste != 0) {
        return -1;
    }
    return count;
}

/* Tests : cas classique, montant nul, rendu exact, cas impossible. */
void test_rendu_monnaie(void) {
    int pieces[] = {50, 20, 10, 5, 2, 1}, pieces2[] = {4, 2};
    int resultat[MAX_PIECES], nb = rendu_monnaie(pieces, 6, 63, resultat);
    assert(nb == 4);
    assert(resultat[0] == 50 && resultat[3] == 1);
    assert(rendu_monnaie(pieces, 6, 0, resultat) == 0);
    assert(rendu_monnaie(pieces, 6, 50, resultat) == 1);
    assert(rendu_monnaie(pieces2, 2, 3, resultat) == -1);
    printf("Tests rendu monnaie : OK\n");
}

/* Affiche le detail d'un rendu, ou un message si impossible. */
void affiche_rendu(const int pieces[], int n, int montant) {
    int resultat[MAX_PIECES], i;
    int nb = rendu_monnaie(pieces, n, montant, resultat);
    if (nb < 0) {
        printf("Montant %d : impossible avec ces pieces\n", montant);
        return;
    }
    printf("Montant %d : %d piece(s) :", montant, nb);
    for (i = 0; i < nb; i++) {
        printf(" %d", resultat[i]);
    }
    printf("\n");
}

int main(void) {
    int pieces[] = {50, 20, 10, 5, 2, 1}, pieces2[] = {4, 2};
    test_rendu_monnaie();
    affiche_rendu(pieces, 6, 63);
    affiche_rendu(pieces2, 2, 3);
    return 0;
}
