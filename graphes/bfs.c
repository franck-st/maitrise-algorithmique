#include <stdio.h>
#include <assert.h>

#define MAX 10

/* BFS depuis depart : remplit visite[] et ordre[] (si non NULL),
   retourne le nombre de sommets visites */
int bfs(int graphe[MAX][MAX], int n, int depart, int visite[], int ordre[]) {
    int file[MAX];
    int debut = 0, fin = 0, compte = 0;
    int i, sommet;
    visite[depart] = 1;
    file[fin++] = depart;
    while (debut < fin) {
        sommet = file[debut++];
        if (ordre != NULL) {
            ordre[compte] = sommet;
        }
        compte++;
        for (i = 0; i < n; i++) {
            if (graphe[sommet][i] == 1 && visite[i] == 0) {
                visite[i] = 1;
                file[fin++] = i;
            }
        }
    }
    return compte;
}

/* nombre de composantes connexes du graphe */
int compterComposantes(int graphe[MAX][MAX], int n) {
    int visite[MAX] = {0};
    int composantes = 0, s;
    for (s = 0; s < n; s++) {
        if (visite[s] == 0) {
            composantes++;
            bfs(graphe, n, s, visite, NULL);  /* marque toute la composante */
        }
    }
    return composantes;
}

void testSommetUnique(void) {
    int graphe[MAX][MAX] = {0}, visite[MAX] = {0}, ordre[MAX];
    assert(bfs(graphe, 1, 0, visite, ordre) == 1);
    assert(ordre[0] == 0);
    printf("test sommet unique : OK\n");
}

void testGrapheConnexe(void) {
    int graphe[MAX][MAX] = {0}, visite[MAX] = {0}, ordre[MAX];
    graphe[0][1] = graphe[1][0] = 1; graphe[0][2] = graphe[2][0] = 1;
    graphe[1][3] = graphe[3][1] = 1; graphe[2][3] = graphe[3][2] = 1;
    assert(bfs(graphe, 4, 0, visite, ordre) == 4);
    assert(ordre[0] == 0 && ordre[1] == 1 && ordre[2] == 2 && ordre[3] == 3);  /* largeur */
    printf("test graphe connexe : OK\n");
}

void testGrapheDeconnecte(void) {
    int graphe[MAX][MAX] = {0}, visite[MAX] = {0}, ordre[MAX];
    graphe[0][1] = graphe[1][0] = 1; graphe[2][3] = graphe[3][2] = 1;
    /* depuis 0, on ne visite que la composante {0, 1} */
    assert(bfs(graphe, 4, 0, visite, ordre) == 2);
    assert(ordre[0] == 0 && ordre[1] == 1);
    assert(compterComposantes(graphe, 4) == 2);
    printf("test graphe deconnecte : OK\n");
}

void testPlusieursComposantes(void) {
    int graphe[MAX][MAX] = {0}, visite[MAX] = {0}, ordre[MAX];
    /* composantes : {0,1,2}, {3,4}, {5} isole */
    graphe[0][1] = graphe[1][0] = 1; graphe[1][2] = graphe[2][1] = 1;
    graphe[3][4] = graphe[4][3] = 1;
    assert(bfs(graphe, 6, 0, visite, ordre) == 3);
    assert(compterComposantes(graphe, 6) == 3);
    printf("test plusieurs composantes : OK\n");
}

int main(void) {
    int graphe[MAX][MAX] = {0}, visite[MAX] = {0}, ordre[MAX];
    int i, n;
    /* 1) tests */
    testSommetUnique(); testGrapheConnexe();
    testGrapheDeconnecte(); testPlusieursComposantes();
    /* 2) exemple affiche : graphe connexe a 4 sommets */
    printf("\nExemple : BFS sur un graphe connexe a 4 sommets\n");
    graphe[0][1] = graphe[1][0] = 1; graphe[0][2] = graphe[2][0] = 1;
    graphe[1][3] = graphe[3][1] = 1; graphe[2][3] = graphe[3][2] = 1;
    n = bfs(graphe, 4, 0, visite, ordre);
    printf("ordre de visite depuis 0 : ");
    for (i = 0; i < n; i++) printf("%d ", ordre[i]);
    printf("\ncomposantes : %d\n", compterComposantes(graphe, 4));
    return 0;
}
