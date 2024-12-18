#include <stdio.h>
#include <assert.h>

#define MAX_OBJETS 10
#define MAX_CAPACITE 20

int max(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

/* Remplit la table dp : dp[i][w] = valeur max avec les i premiers
   objets et une capacite w (programmation dynamique). */
void remplit_dp(const int poids[], const int valeurs[], int n, int capacite,
                int dp[MAX_OBJETS + 1][MAX_CAPACITE + 1]) {
    int i, w;
    assert(n <= MAX_OBJETS && capacite <= MAX_CAPACITE);
    for (i = 1; i <= n; i++) {
        for (w = 0; w <= capacite; w++) {
            if (poids[i - 1] <= w) {
                int avec = valeurs[i - 1] + dp[i - 1][w - poids[i - 1]];
                int sans = dp[i - 1][w];
                dp[i][w] = max(avec, sans);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }
}

/* Valeur maximale tenable dans un sac de capacite donnee. */
int sac_a_dos(const int poids[], const int valeurs[], int n, int capacite) {
    int dp[MAX_OBJETS + 1][MAX_CAPACITE + 1] = {{0}};
    remplit_dp(poids, valeurs, n, capacite, dp);
    return dp[n][capacite];
}

/* Reconstruit les objets choisis par backtracking dans dp.
   Renvoie leur nombre, indices ranges dans choisis[]. */
int objets_choisis(const int poids[], const int valeurs[], int n, int capacite,
                   int choisis[]) {
    int dp[MAX_OBJETS + 1][MAX_CAPACITE + 1] = {{0}};
    int i = n, w = capacite, count = 0;
    remplit_dp(poids, valeurs, n, capacite, dp);
    while (i > 0) {
        if (dp[i][w] != dp[i - 1][w]) {
            choisis[count] = i - 1;
            count++;
            w -= poids[i - 1];
        }
        i--;
    }
    return count;
}

/* Tests : exemple classique, capacite nulle, aucun objet printable. */
void test_sac_a_dos(void) {
    int poids1[] = {2, 3, 4, 5};
    int val1[] = {3, 4, 5, 6};
    int poids2[] = {10, 20};
    int val2[] = {100, 200};
    int choisis[MAX_OBJETS];
    assert(sac_a_dos(poids1, val1, 4, 5) == 7);
    assert(sac_a_dos(poids1, val1, 4, 0) == 0);
    assert(sac_a_dos(poids2, val2, 2, 5) == 0);
    assert(objets_choisis(poids1, val1, 4, 5, choisis) == 2);
    assert(val1[choisis[0]] + val1[choisis[1]] == 7);
    printf("Tests sac a dos : OK\n");
}

/* Exemple affiche : valeur optimale par capacite, puis objets choisis. */
void exemple_sac_a_dos(void) {
    int poids[] = {2, 3, 4, 5};
    int valeurs[] = {3, 4, 5, 6};
    int choisis[MAX_OBJETS];
    int nb, i, w;
    printf("Sac a dos (poids 2,3,4,5 / valeurs 3,4,5,6) :\n");
    for (w = 0; w <= 5; w++) {
        printf("capacite %d -> valeur max %d\n", w, sac_a_dos(poids, valeurs, 4, w));
    }
    nb = objets_choisis(poids, valeurs, 4, 5, choisis);
    printf("Objets choisis (capacite 5) :");
    for (i = 0; i < nb; i++) {
        printf(" %d", choisis[i]);
    }
    printf("\n");
}

int main(void) {
    test_sac_a_dos();
    exemple_sac_a_dos();
    return 0;
}
