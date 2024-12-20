#include <stdio.h>
#include <assert.h>

// Somme des elements d'un tableau d'entiers.
int somme_tableau(const int tab[], int n) {
    int somme = 0;
    int i;
    for (i = 0; i < n; i++) {
        somme = somme + tab[i];
    }
    return somme;
}

// Tests : tableau vide, un element, negatifs, valeurs positives.
void test_somme_tableau(void) {
    int vide[] = {0};
    int un[] = {42};
    int positif[] = {1, 2, 3, 4, 5, 6};
    int negatifs[] = {-1, -2, -3};
    int mixtes[] = {-5, 10, -3, 8};

    assert(somme_tableau(vide, 0) == 0);      // tableau vide
    assert(somme_tableau(un, 1) == 42);       // un seul element
    assert(somme_tableau(positif, 6) == 21);
    assert(somme_tableau(negatifs, 3) == -6); // nombres negatifs
    assert(somme_tableau(mixtes, 4) == 10);   // positives et negatives
    printf("Tests somme_tableau : OK\n");
}

// Exemples affiches.
void exemples_somme_tableau(void) {
    int tab[] = {1, 2, 3, 4, 5, 6};
    int autres[] = {10, 20, 30};
    printf("Somme de {1,2,3,4,5,6} = %d\n", somme_tableau(tab, 6));
    printf("Somme de {10,20,30} = %d\n", somme_tableau(autres, 3));
}

int main(void) {
    int tab[] = {4, 8, 15, 16, 23, 42};
    test_somme_tableau();
    exemples_somme_tableau();
    // Controle explicite supplementaire.
    if (somme_tableau(tab, 6) != 108) {
        printf("Erreur : la somme devrait valoir 108\n");
        return 1;
    }
    return 0;
}
