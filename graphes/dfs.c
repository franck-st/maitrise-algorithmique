#include <stdio.h>
#include <assert.h>

#define MAX 10

/* DFS recursif : remplit visite[] et ordre[] (si non NULL) */
void dfs(int graphe[MAX][MAX], int n, int visite[], int sommet, int ordre[], int *compte) {
    int i;
    visite[sommet] = 1;
    if (ordre != NULL) {
        ordre[*compte] = sommet;
    }
    (*compte)++;
    for (i = 0; i < n; i++) {
        /* on descend d'abord sur le premier voisin non visite */
        if (graphe[sommet][i] == 1 && visite[i] == 0) {
            dfs(graphe, n, visite, i, ordre, compte);
        }
    }
}

int dfsDepuis(int graphe[MAX][MAX], int n, int depart, int visite[], int ordre[]) {
    int compte = 0;
    dfs(graphe, n, visite, depart, ordre, &compte);
    return compte;
}

int compterComposantes(int graphe[MAX][MAX], int n) {
    int visite[MAX] = {0};
    int composantes = 0, s;
    for (s = 0; s < n; s++) {
        if (visite[s] == 0) {
            composantes++;
            dfsDepuis(graphe, n, s, visite, NULL);  /* marque toute la composante */
        }
    }
    return composantes;
}

void testSommetUnique(void) {
    int graphe[MAX][MAX] = {0}, visite[MAX] = {0}, ordre[MAX];
    assert(dfsDepuis(graphe, 1, 0, visite, ordre) == 1 && ordre[0] == 0);
    printf("test sommet unique : OK\n");
}
void testGrapheConnexe(void) {
    int graphe[MAX][MAX] = {0}, visite[MAX] = {0}, ordre[MAX];
    graphe[0][1] = graphe[1][0] = 1; graphe[0][2] = graphe[2][0] = 1;
    graphe[1][3] = graphe[3][1] = 1; graphe[2][3] = graphe[3][2] = 1;
    assert(dfsDepuis(graphe, 4, 0, visite, ordre) == 4);
    assert(ordre[0] == 0 && ordre[1] == 1 && ordre[2] == 3 && ordre[3] == 2);  /* profondeur */
    printf("test graphe connexe : OK\n");
}
void testGrapheDeconnecte(void) {
    int graphe[MAX][MAX] = {0}, visite[MAX] = {0}, ordre[MAX];
    graphe[0][1] = graphe[1][0] = 1; graphe[2][3] = graphe[3][2] = 1;
    assert(dfsDepuis(graphe, 4, 0, visite, ordre) == 2);  /* composante {0, 1} seulement */
    assert(ordre[0] == 0 && ordre[1] == 1);
    assert(compterComposantes(graphe, 4) == 2);
    printf("test graphe deconnecte : OK\n");
}
void testPlusieursComposantes(void) {
    int graphe[MAX][MAX] = {0};
    /* composantes : {0,1,2}, {3,4}, {5} isole */
    graphe[0][1] = graphe[1][0] = 1; graphe[1][2] = graphe[2][1] = 1;
    graphe[3][4] = graphe[4][3] = 1;
    assert(compterComposantes(graphe, 6) == 3);
    printf("test plusieurs composantes : OK\n");
}

int main(void) {
    int graphe[MAX][MAX] = {0}, visite[MAX] = {0}, ordre[MAX];
    int i, n;
    /* tests puis exemple affiche */
    testSommetUnique(); testGrapheConnexe();
    testGrapheDeconnecte(); testPlusieursComposantes();
    printf("\nExemple : DFS sur un graphe connexe a 4 sommets\n");
    graphe[0][1] = graphe[1][0] = 1; graphe[0][2] = graphe[2][0] = 1;
    graphe[1][3] = graphe[3][1] = 1; graphe[2][3] = graphe[3][2] = 1;
    n = dfsDepuis(graphe, 4, 0, visite, ordre);
    printf("ordre de visite depuis 0 : ");
    for (i = 0; i < n; i++) printf("%d ", ordre[i]);
    printf("\ncomposantes : %d\n", compterComposantes(graphe, 4));
    return 0;
}
