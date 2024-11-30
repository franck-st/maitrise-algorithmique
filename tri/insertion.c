#include <stdio.h>
#include <assert.h>

void triInsertion(int tab[], int n) {
    int i, j, cle;
    for (i = 1; i < n; i++) {
        cle = tab[i];
        j = i - 1;
        // decalage des valeurs
        while (j >= 0 && tab[j] > cle) {
            tab[j + 1] = tab[j];
            j--;
        }
        tab[j + 1] = cle;
    }
}

// renvoie 1 si le tableau est trie par ordre croissant
int estTrie(const int tab[], int n) {
    int i;
    for (i = 0; i < n - 1; i++) {
        if (tab[i] > tab[i + 1]) {
            return 0;
        }
    }
    return 1;
}

void afficherTableau(const int tab[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", tab[i]);
    }
    printf("\n");
}

// trie le tableau puis verifie le resultat avec assert
void testerCas(int tab[], int n, const char *nom) {
    triInsertion(tab, n);
    assert(estTrie(tab, n));
    printf("test %-18s : OK -> ", nom);
    afficherTableau(tab, n);
}

void tests(void) {
    int vide[] = {0};
    int un[] = {42};
    int dejaTrie[] = {1, 2, 3, 4, 5};
    int inverse[] = {5, 4, 3, 2, 1};
    int doublons[] = {3, 1, 3, 2, 1, 2};
    int negatifs[] = {-5, 3, -1, 0, -8, 2};

    testerCas(vide, 0, "vide");
    testerCas(un, 1, "un element");
    testerCas(dejaTrie, 5, "deja trie");
    testerCas(inverse, 5, "inverse");
    testerCas(doublons, 6, "doublons");
    testerCas(negatifs, 6, "negatifs");
}

int main(void) {
    int tab[] = {12, 11, 13, 5, 6};
    int n = 5;
    int autre[] = {8, -4, 8, 1, 0, -4};
    int m = 6;

    printf("=== Tests du tri par insertion ===\n");
    tests();

    printf("=== Exemples ===\n");
    printf("exemple 1 avant : ");
    afficherTableau(tab, n);
    triInsertion(tab, n);
    printf("exemple 1 apres : ");
    afficherTableau(tab, n);

    printf("exemple 2 avant : ");
    afficherTableau(autre, m);
    triInsertion(autre, m);
    printf("exemple 2 apres : ");
    afficherTableau(autre, m);

    return 0;
}
