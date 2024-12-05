#include <stdio.h>
#include <assert.h>

// Compte les elements pairs et impairs d'un tableau d'entiers.
// Les nombres negatifs sont acceptes : -4 est pair, -3 est impair.
void compter_pairs_impairs(const int tab[], int n, int *pairs, int *impairs) {
    int i;
    *pairs = 0;
    *impairs = 0;
    for (i = 0; i < n; i++) {
        if (tab[i] % 2 == 0) {
            (*pairs)++;
        } else {
            (*impairs)++;
        }
    }
}

// Verifie un cas precise avec des compteurs attendus.
void verifier_cas(const int tab[], int n, int pairs_attendus, int impairs_attendus) {
    int pairs;
    int impairs;
    compter_pairs_impairs(tab, n, &pairs, &impairs);
    assert(pairs == pairs_attendus);
    assert(impairs == impairs_attendus);
}

void test_pairs_impairs(void) {
    int vide[] = {0};
    int un_pair[] = {4};
    int un_impair[] = {7};
    int mixtes[] = {3, 8, 11, 14, 17, 20};
    int negatifs[] = {-4, -3, -2, -1};
    int tous_pairs[] = {2, 4, 6, 8};

    verifier_cas(vide, 0, 0, 0);        // tableau vide
    verifier_cas(un_pair, 1, 1, 0);     // un seul element pair
    verifier_cas(un_impair, 1, 0, 1);   // un seul element impair
    verifier_cas(mixtes, 6, 3, 3);
    verifier_cas(negatifs, 4, 2, 2);    // nombres negatifs
    verifier_cas(tous_pairs, 4, 4, 0);  // que des pairs
    printf("Tests pairs_impairs : OK\n");
}

void exemples_pairs_impairs(void) {
    int tab[] = {3, 8, 11, 14, 17, 20};
    int autres[] = {1, 2, 3, 4, 5};
    int pairs;
    int impairs;

    compter_pairs_impairs(tab, 6, &pairs, &impairs);
    printf("{3,8,11,14,17,20} : %d pairs, %d impairs\n", pairs, impairs);

    compter_pairs_impairs(autres, 5, &pairs, &impairs);
    printf("{1,2,3,4,5} : %d pairs, %d impairs\n", pairs, impairs);
}

int main(void) {
    test_pairs_impairs();
    exemples_pairs_impairs();
    return 0;
}
