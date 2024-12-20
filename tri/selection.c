#include <stdio.h>
#include <assert.h>

void triSelection(int tab[], int n) {
    int i, j, min, temp;
    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++) {
            if (tab[j] < tab[min]) {
                min = j;
            }
        }
        temp = tab[i];
        tab[i] = tab[min];
        tab[min] = temp;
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
    triSelection(tab, n);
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
    int valeurs[] = {64, 25, 12, 22, 11};
    int n = 5;
    int autre[] = {7, -2, 7, 0, -2, 5};
    int m = 6;

    printf("=== Tests du tri par selection ===\n");
    tests();

    printf("=== Exemples ===\n");
    printf("exemple 1 avant : ");
    afficherTableau(valeurs, n);
    triSelection(valeurs, n);
    printf("exemple 1 apres : ");
    afficherTableau(valeurs, n);

    printf("exemple 2 avant : ");
    afficherTableau(autre, m);
    triSelection(autre, m);
    printf("exemple 2 apres : ");
    afficherTableau(autre, m);

    return 0;
}
