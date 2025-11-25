#include <stdio.h>


#include "arbrebin.h"
#include "assert.h"
#include "bfile.h"

void Decoder(FILE *fichier_encode, FILE *fichier_decode, Arbre ArbreHuffman) {
    BFILE *bf_encode;
   // BFILE *bf_decode;
    int bit;
    int fin = 0;
    int nb_elt = 0;
    Arbre a;
    bf_encode = bstart(fichier_encode, "r");
    //bf_decode = bstart(fichier_decode, "w");
    if (!bf_encode) {return;} // si probleme 

    while (((bit = bitread(bf_encode)) != -1) && !fin) {
        //printf("Bit lu : %d\n", bit);
        
        a = ArbreHuffman;

        while (!(EstVide(FilsGauche(a)) && EstVide(FilsDroit(a))) && bit != -1 && !fin) {
            //printf("Noeud interne\n");
            if (bit == 1)
                a = FilsGauche(a);
            else
                a = FilsDroit(a);

            bit = bitread(bf_encode);
            //printf("Bit lu : %d\n", bit);
            if (bit == -1){
                fin = 1;
            }; // si fin de fichier
        }

        printf("Caractere decode : %c\n     --> ecriture dans le fichier\n", Etiq(a));
        //printf("ecriture dans le fichier de sortie ...\n");
        nb_elt++;
        fputc(Etiq(a), fichier_decode);  // écriture propre
        //fseek(fichier_decode, 0, SEEK_SET);
        //printf("... fin\n");
         // écriture en binaire mais pas possible ici
    }

    bstop(bf_encode);
    printf("Nombre d'elements decodes : %d\n", nb_elt);
}

int main(int argc, char *argv[]) {
    FILE *fichier_encode = fopen(argv[1], "r");
    FILE *fichier_decode = fopen(argv[2], "w");
    printf("Lecture de l'arbre\n");
    Arbre ArbreHuffman = LireArbre(fichier_encode);
    printf("--> Decodage\n");
    Decoder(fichier_encode, fichier_decode, ArbreHuffman);

    fclose(fichier_encode);
    fclose(fichier_decode);
    
    return 0;
}
