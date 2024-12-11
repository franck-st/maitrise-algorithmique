#include <stdio.h>
#include <assert.h>

#define CAPACITE 5

int file[CAPACITE];
int debut = 0;
int fin = 0;

int estVide(void) {
    return debut == fin;
}
int estPleine(void) {
    return fin == CAPACITE;
}
int taille(void) {
    return fin - debut;
}

void enfiler(int valeur) {
    assert(!estPleine());  /* debordement : capacite depassee */
    file[fin] = valeur;
    fin++;
}
int defiler(void) {
    int valeur;
    assert(!estVide());  /* sous-debordement : file vide */
    valeur = file[debut];
    debut++;
    if (debut == fin) { debut = 0; fin = 0; }  /* file videe : reset des indices */
    return valeur;
}
int teteDeFile(void) {
    assert(!estVide());
    return file[debut];
}
void vider(void) {
    debut = 0;
    fin = 0;
}

void testFileVide(void) {
    vider();
    assert(estVide() && !estPleine() && taille() == 0);
    printf("test file vide : OK\n");
}
void testUnElement(void) {
    vider();
    enfiler(4);
    assert(!estVide() && taille() == 1 && teteDeFile() == 4);  /* consultation sans defiler */
    assert(defiler() == 4 && estVide());
    printf("test un element : OK\n");
}
void testPlusieursOperations(void) {
    vider();
    enfiler(4); enfiler(8); enfiler(15);
    assert(taille() == 3 && teteDeFile() == 4);
    assert(defiler() == 4 && defiler() == 8);
    enfiler(16);  /* reenfiler apres des defilements */
    assert(defiler() == 15 && defiler() == 16 && estVide());
    printf("test plusieurs operations : OK\n");
}
void testCapaciteMax(void) {
    int i;
    vider();
    for (i = 0; i < CAPACITE; i++) enfiler(i * 2);
    assert(estPleine() && taille() == CAPACITE);
    for (i = 0; i < CAPACITE; i++) assert(defiler() == i * 2);  /* ordre FIFO */
    assert(estVide());
    enfiler(99);  /* indices reinitialises : on peut reenfiler */
    assert(taille() == 1 && teteDeFile() == 99);
    printf("test capacite max : OK\n");
}

int main(void) {
    int a, b, c;
    /* tests puis exemples affiches */
    testFileVide(); testUnElement();
    testPlusieursOperations(); testCapaciteMax();
    printf("\nExemples :\n");
    vider();
    enfiler(4); enfiler(8); enfiler(15);
    a = defiler(); b = defiler(); c = defiler();
    printf("defilements : %d %d %d\n", a, b, c);
    printf("file vide ? %s\n", estVide() ? "oui" : "non");
    enfiler(16); enfiler(23);
    printf("tete : %d, taille : %d\n", teteDeFile(), taille());
    return 0;
}
