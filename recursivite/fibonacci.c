#include <stdio.h>
#include <assert.h>

// Suite de Fibonacci recursive : F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2).
int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Tests avec les premieres valeurs connues de la suite.
void test_fibonacci(void) {
    assert(fibonacci(0) == 0);   // cas limite
    assert(fibonacci(1) == 1);   // cas limite
    assert(fibonacci(2) == 1);
    assert(fibonacci(3) == 2);
    assert(fibonacci(4) == 3);
    assert(fibonacci(5) == 5);
    assert(fibonacci(6) == 8);
    assert(fibonacci(7) == 13);
    assert(fibonacci(8) == 21);
    assert(fibonacci(10) == 55);
    assert(fibonacci(20) == 6765);
    printf("Tests fibonacci : OK\n");
}

// Affiche les 15 premiers termes (au-dela, la recursion simple est lente).
void exemples_fibonacci(void) {
    int n;
    for (n = 0; n < 15; n++) {
        printf("F(%d) = %d\n", n, fibonacci(n));
    }
}

int main(void) {
    test_fibonacci();
    exemples_fibonacci();
    // Controle explicite : F(15) doit valoir 610.
    if (fibonacci(15) != 610) {
        printf("Erreur : F(15) devrait valoir 610\n");
        return 1;
    }
    return 0;
}
