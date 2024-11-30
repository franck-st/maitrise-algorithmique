#include <stdio.h>
#include <assert.h>

void triBulles(int tab[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        // on compare les cases voisines
        for (j = 0; j < n - i - 1; j++) {
            if (tab[j] > tab[j + 1]) {
                temp = tab[j];
                tab[j] = tab[j + 1];
                tab[j + 1] = temp;
            }
        }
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
    triBulles(tab, n);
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
    int nombres[] = {45, 12, 67, 23, 5, 34};
    int n = 6;
    int autre[] = {9, -3, 9, 0, 4};
    int m = 5;

    printf("=== Tests du tri a bulles ===\n");
    tests();

    printf("=== Exemples ===\n");
    printf("exemple 1 avant : ");
    afficherTableau(nombres, n);
    triBulles(nombres, n);
    printf("exemple 1 apres : ");
    afficherTableau(nombres, n);

    printf("exemple 2 avant : ");
    afficherTableau(autre, m);
    triBulles(autre, m);
    printf("exemple 2 apres : ");
    afficherTableau(autre, m);

    return 0;
}
