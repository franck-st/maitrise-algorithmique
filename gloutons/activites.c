#include <stdio.h>
#include <assert.h>

#define MAX_ACTIVITES 10

/* Selection gloutonne sur des activites deja triees par fin croissante :
   on retient une activite si elle commence apres la fin de la derniere
   retenue. Renvoie le nombre d'activites choisies (indices dans selection[]). */
int selection_activites(const int debut[], const int fin[], int n,
                        int selection[]) {
    int derniere_fin = 0, count = 0, i;
    for (i = 0; i < n; i++) {
        if (debut[i] >= derniere_fin) {
            selection[count] = i;
            count++;
            derniere_fin = fin[i];
        }
    }
    return count;
}

/* Tests : exemple classique, aucune incompatibilite, toutes incompatibles. */
void test_activites(void) {
    int debut1[] = {1, 3, 0, 5, 8, 5};
    int fin1[] = {2, 4, 6, 7, 9, 9};
    int debut2[] = {1, 3, 5};
    int fin2[] = {2, 4, 6};
    int debut3[] = {1, 2, 3};
    int fin3[] = {9, 9, 9};
    int sel[MAX_ACTIVITES];
    int nb = selection_activites(debut1, fin1, 6, sel);
    assert(nb == 4);
    assert(sel[0] == 0 && sel[1] == 1 && sel[2] == 3 && sel[3] == 4);
    assert(selection_activites(debut2, fin2, 3, sel) == 3);
    assert(selection_activites(debut3, fin3, 3, sel) == 1);
    assert(selection_activites(debut1, fin1, 0, sel) == 0);
    printf("Tests activites : OK\n");
}

/* Exemple affiche : indices des activites retenues. */
void exemple_activites(void) {
    int debut[] = {1, 3, 0, 5, 8, 5};
    int fin[] = {2, 4, 6, 7, 9, 9};
    int sel[MAX_ACTIVITES];
    int nb = selection_activites(debut, fin, 6, sel);
    int i;
    printf("Activites retenues :");
    for (i = 0; i < nb; i++) {
        printf(" %d", sel[i]);
    }
    printf(" (%d au total)\n", nb);
}

int main(void) {
    test_activites();
    exemple_activites();
    return 0;
}
