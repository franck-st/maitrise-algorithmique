#include <stdio.h>
#include <assert.h>

// Factorielle recursive : n! = n * (n-1)!, avec 0! = 1.
int factorielle(int n) {
    // cas de base
    if (n == 0) {
        return 1;
    }
    return n * factorielle(n - 1);
}

// Tests unitaires avec des resultats attendus connus.
void test_factorielle(void) {
    assert(factorielle(0) == 1);  // cas limite : 0! = 1
    assert(factorielle(1) == 1);  // cas limite : 1! = 1
    assert(factorielle(2) == 2);
    assert(factorielle(3) == 6);
    assert(factorielle(4) == 24);
    assert(factorielle(5) == 120);
    assert(factorielle(6) == 720);
    assert(factorielle(7) == 5040);
    assert(factorielle(10) == 3628800);
    printf("Tests factorielle : OK\n");
}

// Exemples affiches : 12! tient dans un int, 13! deborderait.
void exemples_factorielle(void) {
    int n;
    for (n = 0; n <= 12; n++) {
        printf("%d! = %d\n", n, factorielle(n));
    }
}

int main(void) {
    test_factorielle();
    exemples_factorielle();
    // Controle explicite supplementaire.
    if (factorielle(8) != 40320) {
        printf("Erreur : 8! devrait valoir 40320\n");
        return 1;
    }
    return 0;
}
