#include <stdio.h>
#include <assert.h>

#define TAILLE_MEMO 51

long long memo[TAILLE_MEMO];

/* Initialise la memoisation : -1 signifie "pas encore calcule". */
void memo_init(void) {
    int i;
    for (i = 0; i < TAILLE_MEMO; i++) {
        memo[i] = -1;
    }
}

/* Fibonacci avec memoisation : chaque valeur n'est calculee qu'une fois. */
long long fib(int n) {
    if (n <= 1) {
        return n;
    }
    if (memo[n] != -1) {
        return memo[n];
    }
    memo[n] = fib(n - 1) + fib(n - 2);
    return memo[n];
}

/* Version naive recursive, pour verifier fib sur les petites valeurs. */
long long fib_naif(int n) {
    if (n <= 1) {
        return n;
    }
    return fib_naif(n - 1) + fib_naif(n - 2);
}

/* Tests : cas de base, valeurs connues, accord avec la version naive. */
void test_fib(void) {
    memo_init();
    assert(fib(0) == 0);
    assert(fib(1) == 1);
    assert(fib(2) == 1);
    assert(fib(3) == 2);
    assert(fib(5) == 5);
    assert(fib(6) == 8);
    assert(fib(10) == 55);
    assert(fib(20) == 6765);
    assert(fib(25) == 75025);
    assert(fib(30) == 832040);
    assert(fib(40) == 102334155LL);
    assert(fib(50) == 12586269025LL);
    assert(fib(15) == fib_naif(15));
    assert(fib(20) == fib_naif(20));
    printf("Tests fibonacci : OK\n");
}

/* Exemples : petites valeurs puis grandes valeurs sans debordement. */
void exemple_fib(void) {
    int i;
    memo_init();
    printf("Valeurs de Fibonacci :\n");
    for (i = 0; i <= 10; i++) {
        printf("fib(%2d) = %lld\n", i, fib(i));
    }
    printf("fib(40) = %lld\n", fib(40));
    printf("fib(50) = %lld (depasse int, tient dans long long)\n", fib(50));
}

int main(void) {
    test_fib();
    exemple_fib();
    return 0;
}
