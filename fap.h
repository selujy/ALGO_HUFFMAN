#ifndef _FAP_H_
#define _FAP_H_

#define NMAX 100

typedef struct cellule{
    float e; // elem e
    int p; // priorité de l'elem e
} cell;

typedef struct fileprio {
    // cell *tab;
    cell tab[NMAX];
    int nb_e; // nb d'elem present dans la fap < NMAX
} fap;


fap fapvide();

int estVide(fap f);

void addElem(float elem,int prio);

cell extraire(fap f);

void inserer(fap *f,cell c);

#endif
