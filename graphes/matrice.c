#include <stdio.h>
#include <string.h>
#include <assert.h>

#define MAX 10

void ajouterArete(int graphe[MAX][MAX], int a, int b) {
    graphe[a][b] = 1;
    graphe[b][a] = 1;  /* graphe non oriente : arete dans les deux sens */
}

int degre(int graphe[MAX][MAX], int n, int sommet) {
    int d = 0, i;
    for (i = 0; i < n; i++) {
        if (graphe[sommet][i] == 1) d++;
    }
    return d;
}

int estSymetrique(int graphe[MAX][MAX], int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (graphe[i][j] != graphe[j][i]) return 0;
        }
    }
    return 1;
}

int main(void) {
    int graphe[MAX][MAX] = {0};
    int i, j;
    /* 1) tests */
    assert(degre(graphe, 1, 0) == 0 && estSymetrique(graphe, 1));  /* sommet unique */
    printf("test sommet unique : OK\n");
    ajouterArete(graphe, 0, 1); ajouterArete(graphe, 0, 2);
    ajouterArete(graphe, 1, 3); ajouterArete(graphe, 2, 3);
    assert(graphe[0][1] == 1 && graphe[1][0] == 1 && graphe[0][3] == 0);
    assert(degre(graphe, 4, 0) == 2 && degre(graphe, 4, 3) == 2 && estSymetrique(graphe, 4));
    printf("test graphe connexe : OK\n");
    /* cas limite : graphe deconnecte, deux aretes separees */
    memset(graphe, 0, sizeof graphe);
    ajouterArete(graphe, 0, 1); ajouterArete(graphe, 2, 3);
    assert(graphe[0][1] == 1 && graphe[0][2] == 0 && degre(graphe, 4, 0) == 1 && degre(graphe, 4, 2) == 1);
    printf("test graphe deconnecte : OK\n");
    /* 2) exemple affiche : graphe connexe a 4 sommets */
    memset(graphe, 0, sizeof graphe);
    ajouterArete(graphe, 0, 1); ajouterArete(graphe, 0, 2);
    ajouterArete(graphe, 1, 3); ajouterArete(graphe, 2, 3);
    printf("\nExemple : matrice d'un graphe non oriente a 4 sommets\n");
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) printf("%d ", graphe[i][j]);
        printf("\n");
    }
    for (i = 0; i < 4; i++) {
        printf("degre du sommet %d : %d\n", i, degre(graphe, 4, i));
    }
    return 0;
}
