#include <stdio.h>
#include <assert.h>

int rechercheDicho(int tab[], int n, int cherche) {
    int gauche = 0;
    int droite = n - 1;
    int milieu;
    while (gauche <= droite) {
        milieu = (gauche + droite) / 2;
        if (tab[milieu] == cherche) {
            return milieu;
        }
        if (tab[milieu] < cherche) {
            gauche = milieu + 1;
        } else {
            droite = milieu - 1;
        }
    }
    return -1;
}

// renvoie 1 si le tableau est trie (precondition de la recherche)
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

// verifie l'indice exact renvoye par la recherche
void testerCas(int tab[], int n, int cherche, int attendu, const char *nom) {
    int obtenu = rechercheDicho(tab, n, cherche);
    assert(obtenu == attendu);
    printf("test %-24s : OK (indice %d)\n", nom, obtenu);
}

// doublons : l'indice exact varie, on verifie la valeur pointee
void testerPresent(int tab[], int n, int cherche, const char *nom) {
    int idx = rechercheDicho(tab, n, cherche);
    assert(idx >= 0 && tab[idx] == cherche);
    printf("test %-24s : OK (indice %d)\n", nom, idx);
}

void tests(void) {
    int tab[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int un[] = {5};
    int vide[] = {0};
    int negatifs[] = {-9, -4, 0, 2, 7};
    int doublons[] = {1, 2, 2, 2, 3};

    assert(estTrie(tab, 10));

    testerCas(tab, 10, 2, 0, "premier element");
    testerCas(tab, 10, 23, 5, "element du milieu");
    testerCas(tab, 10, 91, 9, "dernier element");
    testerCas(tab, 10, 1, -1, "absent plus petit");
    testerCas(tab, 10, 100, -1, "absent plus grand");
    testerCas(un, 1, 5, 0, "un element present");
    testerCas(vide, 0, 3, -1, "tableau vide");
    testerCas(negatifs, 5, -4, 1, "valeur negative");
    testerPresent(doublons, 5, 2, "doublons");
}

int main(void) {
    int tab[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n = 10;

    printf("=== Tests ===\n");
    tests();
    printf("=== Exemples ===\n");
    printf("tableau trie : ");
    afficherTableau(tab, n);
    printf("recherche de 23 : indice %d\n", rechercheDicho(tab, n, 23));
    printf("recherche de 7 : indice %d (-1 si absent)\n", rechercheDicho(tab, n, 7));

    return 0;
}
