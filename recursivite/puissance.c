#include <stdio.h>
#include <assert.h>

// Puissance recursive : nombre^exposant, exposant >= 0 uniquement.
int puissance(int nombre, int exposant) {
    if (exposant == 0) {
        return 1;
    }
    // recursive aussi
    return nombre * puissance(nombre, exposant - 1);
}

// Tests avec resultats attendus, exposants positifs ou nuls seulement.
void test_puissance(void) {
    assert(puissance(2, 0) == 1);     // cas limite : exposant 0
    assert(puissance(5, 0) == 1);     // tout nombre^0 = 1
    assert(puissance(7, 1) == 7);     // cas limite : exposant 1
    assert(puissance(2, 10) == 1024);
    assert(puissance(3, 5) == 243);
    assert(puissance(5, 3) == 125);
    assert(puissance(10, 6) == 1000000);
    assert(puissance(-2, 3) == -8);   // base negative, exposant impair
    assert(puissance(-2, 4) == 16);   // base negative, exposant pair
    assert(puissance(1, 100) == 1);   // 1 reste 1
    printf("Tests puissance : OK\n");
}

// Exemples affiches avec des valeurs qui ne debordent pas d'un int.
void exemples_puissance(void) {
    printf("2^10 = %d\n", puissance(2, 10));
    printf("3^4 = %d\n", puissance(3, 4));
    printf("(-3)^3 = %d\n", puissance(-3, 3));
    printf("9^0 = %d\n", puissance(9, 0));
}

int main(void) {
    test_puissance();
    exemples_puissance();
    // Controle explicite supplementaire.
    if (puissance(4, 4) != 256) {
        printf("Erreur : 4^4 devrait valoir 256\n");
        return 1;
    }
    return 0;
}
