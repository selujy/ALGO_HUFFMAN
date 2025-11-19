#include <stdio.h>
#include <stdlib.h>

Arbre huffman(liste_c S){
    int i = 1;
    int j = 0;
    noeud x,y,z;
    FaP F = FaPVide();
    cellule s = S.tete;
    while(s!=NULL){
        z = noeud(ArbreVide(),s.symnbole,s.poid,ArbreVide());
        inserer(F,z,s.poid);
        s = s.suivant;
    }
    for(i;i++;i<taille(S)){
        x = extraire(F);
        y = extraire(F);
        z = noeud(x,s.symbole,x.poid+y.poid,y);
        inserer(F,z,z.poid);
    }
    return extraire(F)
}