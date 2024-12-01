#include <stdio.h>
#include <assert.h>

int rechercheLineaire(int tab[], int n, int cherche) {
    int i;
    for (i = 0; i < n; i++) {
        if (tab[i] == cherche) {
            return i;
        }
    }
    return -1;
}

void afficherTableau(const int tab[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", tab[i]);
    }
    printf("\n");
}

// verifie que la recherche renvoie l'indice attendu
void testerCas(int tab[], int n, int cherche, int attendu, const char *nom) {
    int obtenu = rechercheLineaire(tab, n, cherche);
    assert(obtenu == attendu);
    printf("test %-26s : OK (indice %d)\n", nom, obtenu);
}

void tests(void) {
    int tab[] = {4, 8, 15, 16, 23, 42};
    int doublons[] = {7, 3, 7, 7, 1};
    int negatifs[] = {-4, -9, 0, 2};
    int un[] = {5};
    int vide[] = {0};

    testerCas(tab, 6, 4, 0, "premier element");
    testerCas(tab, 6, 16, 3, "element du milieu");
    testerCas(tab, 6, 42, 5, "dernier element");
    testerCas(tab, 6, 99, -1, "element absent");
    testerCas(doublons, 5, 7, 0, "doublons : 1re occurrence");
    testerCas(negatifs, 4, -9, 1, "valeur negative");
    testerCas(un, 1, 5, 0, "un element present");
    testerCas(un, 1, 8, -1, "un element absent");
    testerCas(vide, 0, 3, -1, "tableau vide");
}

int main(void) {
    int tab[] = {4, 8, 15, 16, 23, 42};
    int n = 6;

    printf("=== Tests ===\n");
    tests();
    printf("=== Exemples ===\n");
    printf("tableau : ");
    afficherTableau(tab, n);
    printf("recherche de 16 : indice %d\n", rechercheLineaire(tab, n, 16));
    printf("recherche de 100 : indice %d (absent)\n", rechercheLineaire(tab, n, 100));

    return 0;
}
