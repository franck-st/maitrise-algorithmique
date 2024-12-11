#include <stdio.h>
#include <assert.h>

#define CAPACITE 5

int pile[CAPACITE];
int sommet = -1;

int estVide(void) {
    return sommet == -1;
}
int estPleine(void) {
    return sommet == CAPACITE - 1;
}
int taille(void) {
    return sommet + 1;
}

void empiler(int valeur) {
    assert(!estPleine());  /* debordement : capacite depassee */
    sommet++;
    pile[sommet] = valeur;
}
int depiler(void) {
    int valeur;
    assert(!estVide());  /* sous-debordement : pile vide */
    valeur = pile[sommet];
    sommet--;
    return valeur;
}
int sommetDePile(void) {
    assert(!estVide());
    return pile[sommet];
}
void vider(void) {
    sommet = -1;
}

void testPileVide(void) {
    vider();
    assert(estVide() && !estPleine() && taille() == 0);
    printf("test pile vide : OK\n");
}
void testUnElement(void) {
    vider();
    empiler(42);
    assert(!estVide() && taille() == 1 && sommetDePile() == 42);  /* consultation sans depiler */
    assert(depiler() == 42 && estVide());
    printf("test un element : OK\n");
}
void testPlusieursOperations(void) {
    vider();
    empiler(10); empiler(20); empiler(30);
    assert(taille() == 3 && sommetDePile() == 30);
    assert(depiler() == 30 && depiler() == 20);
    empiler(40);  /* reempiler apres des depilements */
    assert(depiler() == 40 && depiler() == 10 && estVide());
    printf("test plusieurs operations : OK\n");
}
void testCapaciteMax(void) {
    int i;
    vider();
    for (i = 0; i < CAPACITE; i++) empiler(i * 10);
    assert(estPleine() && taille() == CAPACITE);
    for (i = CAPACITE - 1; i >= 0; i--) assert(depiler() == i * 10);  /* ordre LIFO */
    assert(estVide());
    printf("test capacite max : OK\n");
}

int main(void) {
    int a, b, c;
    /* tests puis exemples affiches */
    testPileVide(); testUnElement();
    testPlusieursOperations(); testCapaciteMax();
    printf("\nExemples :\n");
    vider();
    empiler(10); empiler(20); empiler(30);
    a = depiler(); b = depiler(); c = depiler();
    printf("depilements : %d %d %d\n", a, b, c);
    printf("pile vide ? %s\n", estVide() ? "oui" : "non");
    empiler(7); empiler(8);
    printf("sommet : %d, taille : %d\n", sommetDePile(), taille());
    return 0;
}
