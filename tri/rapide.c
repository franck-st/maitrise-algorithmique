#include <stdio.h>
#include <assert.h>

int partition(int tab[], int bas, int haut) {
    int pivot = tab[haut];
    int i = bas - 1;
    int j, temp;
    for (j = bas; j < haut; j++) {
        if (tab[j] <= pivot) {
            i++;
            temp = tab[i];
            tab[i] = tab[j];
            tab[j] = temp;
        }
    }
    temp = tab[i + 1];
    tab[i + 1] = tab[haut];
    tab[haut] = temp;
    return i + 1;
}

void triRapide(int tab[], int bas, int haut) {
    if (bas < haut) {
        // pivot a la fin
        int p = partition(tab, bas, haut);
        triRapide(tab, bas, p - 1);
        triRapide(tab, p + 1, haut);
    }
}

// interface simplifiee : trie les n premieres cases
void trierTableau(int tab[], int n) {
    if (n > 1) {
        triRapide(tab, 0, n - 1);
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

// copie src dans dst, case par case
void copierTableau(const int src[], int dst[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

// trie le tableau puis verifie le resultat avec assert
void testerCas(int tab[], int n, const char *nom) {
    trierTableau(tab, n);
    assert(estTrie(tab, n));
    printf("test %-18s : OK -> ", nom);
    afficherTableau(tab, n);
}

void tests(void) {
    int vide[] = {0};
    int un[] = {42};
    int dejaTrie[] = {1, 2, 3, 4, 5, 6};
    int inverse[] = {6, 5, 4, 3, 2, 1};
    int doublons[] = {4, 2, 4, 1, 2, 4, 1};
    int negatifs[] = {-3, 5, -7, 0, 5, -1};
    int toutesEgales[] = {3, 3, 3, 3};

    testerCas(vide, 0, "vide");
    testerCas(un, 1, "un element");
    testerCas(dejaTrie, 6, "deja trie");
    testerCas(inverse, 6, "inverse");
    testerCas(doublons, 7, "doublons");
    testerCas(negatifs, 6, "negatifs");
    testerCas(toutesEgales, 4, "toutes egales");
}

int main(void) {
    int original[] = {10, 7, 8, 9, 1, 5};
    int n = 6;
    int copie[6];
    int autre[] = {3, -1, 3, 0, -1, 2, 2};
    int m = 7;

    printf("=== Tests du tri rapide ===\n");
    tests();

    printf("=== Exemples ===\n");
    printf("exemple 1 avant : ");
    afficherTableau(original, n);
    copierTableau(original, copie, n);
    trierTableau(copie, n);
    printf("exemple 1 apres : ");
    afficherTableau(copie, n);
    printf("original inchange : ");
    afficherTableau(original, n);

    printf("exemple 2 avant : ");
    afficherTableau(autre, m);
    trierTableau(autre, m);
    printf("exemple 2 apres : ");
    afficherTableau(autre, m);

    return 0;
}
