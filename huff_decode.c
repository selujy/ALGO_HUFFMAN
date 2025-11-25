#include <stdio.h>

#include "arbrebin.h"
#include "assert.h"
#include "bfile.h"

void Decoder(FILE *fichier_encode, FILE *fichier_decode, Arbre ArbreHuffman) {
    BFILE *bf_encode, *bf_decode;
    int bit;
    bf_encode = bstart(fichier_encode, "r");
    bf_decode = bstart(fichier_decode, "w");
    bit = bitread(bf_encode);
    while (!beof(bf_encode) && bit!=-1){

        Arbre a = ArbreHuffman;
        while(!(EstVide(FilsGauche(a)) && EstVide(FilsDroit(a)))){//tant qu'on a pas une feuille on passe pas au caractere suivant 
            if(bit){
                a = FilsGauche(a);
            }else{
                a = FilsDroit(a);
            }
            bit = bitread(bf_encode);
            if (bit == -1 && beof(bf_encode)){ // si fin ou autre erreur
                break;
            }
        }
        Element car = Etiq(a);
        if (bitwrite(bf_decode, car)){
            printf("Erreur ecriture fichier decode\n");
            
        }

        
    }
    bstop(bf_encode);
    bstop(bf_decode);    
    AfficherArbre(ArbreHuffman);
    printf("Programme non realise (Decoder)\n");
}

int main(int argc, char *argv[]) {
    FILE *fichier_encode = fopen(argv[1], "r");
    FILE *fichier_decode = fopen(argv[2], "w");

    Arbre ArbreHuffman = LireArbre(fichier_encode);

    Decoder(fichier_encode, fichier_decode, ArbreHuffman);

    fclose(fichier_encode);
    fclose(fichier_decode);
    
    return 0;
}
