#include "arbrebin.h"
#include "bfile.h"
#include "fap.h"
#include "huffman_code.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int tab[256];
} TableOcc_t;

cod HuffmanCode[256];
int tmp[256] = {0};
int len = 0;

void initTabOcc(TableOcc_t *T){
    int i;
    for (i = 0; i < 256; i++){
        T->tab[i]=0;
    }
}

void ConstruireTableOcc(FILE *f, TableOcc_t *TableOcc) {
    int i;
    int c;
    initTabOcc(TableOcc);
    c = fgetc(f);
    while (c != EOF) {
        TableOcc->tab[c]++;
        c = fgetc(f);
    };

    for (i = 0; i < 256; i++) {
        if (TableOcc->tab[i] != 0)
            printf("Occurences du caractere %c (code %d) : %d\n", i, i,
                   TableOcc->tab[i]);
    }
}

int nbChar(TableOcc_t T){
    int nb = 0;
    int i;
     for (i = 0; i < 256; i++) {
        if (T.tab[i] != 0) nb++;
    }
    return nb;
}

fap InitHuffman(TableOcc_t *TableOcc) {
    fap file = creer_fap_vide();
    for(int i = 0; i < 256; i++) {
        if (TableOcc->tab[i] != 0) {
            Arbre e = ArbreVide();
            Arbre elt = NouveauNoeud(e, (unsigned char)i, e);
            file = inserer(file, elt, TableOcc->tab[i]);
        }
    }
    return file;
}

Arbre ConstruireArbre(fap file) {
    
    while(1) {

        Arbre g,d;
        int p1,p2;
        file = extraire(file, &g, &p1);

        if(est_fap_vide(file)){
            return g;
        }
        file = extraire(file, &d, &p2);
        file = inserer(file,NouveauNoeud(g, 0, d),p1+p2);
    }
}

//OK sur un petit exemple
void ConstruireCode(Arbre huff){
    if(!huff->fd && !huff->fg){
        HuffmanCode[huff->etiq].lg = len;
        for(int i=0;i<len;i++){
            HuffmanCode[huff->etiq].code[i] = tmp[i];
        }
        return;
    }
    if(huff->fg){
        tmp[len] = 1;
        len++;
        ConstruireCode(huff->fg);
        len--;
    }
    if(huff->fd){
        tmp[len] = 0;
        len++;
        ConstruireCode(huff->fd);
        len--;
    }
}

void Encoder(FILE *fic_in, FILE *fic_out, Arbre ArbreHuffman) {
    int code_len;

    
    EcrireArbre(fic_out, ArbreHuffman);

   
    long pos = ftell(fic_in); //pos actu
    fseek(fic_in, 0, SEEK_END);
    uint32_t taille_originale = ftell(fic_in);  // longueur en octets
                                                // permet de dire au decodeur combien de bit lire (car on peut avoir des 0 de padding a la fin (càd des 0 en plus pour faire un octet complet))
    fseek(fic_in, pos, SEEK_SET);    // retour au debut pour ecrire a l'endroit, dans encode plutot que dans decode 


    fwrite(&taille_originale, sizeof(uint32_t), 1, fic_out);


    BFILE *bf_out = bstart(fic_out, "w");
    if (!bf_out) return;

    int c = fgetc(fic_in);
    while (c != EOF) {
        code_len = HuffmanCode[c].lg;

        // si on a un symbole unique dans le fichier, pas necessaire si on dit qu'on aura tjr ua moins 2 symbole
        if (code_len == 0) {
            bitwrite(bf_out, 0);
        } else {
            for (int i = 0; i < code_len; i++) {
                bitwrite(bf_out, HuffmanCode[c].code[i]);
            }
        }

        c = fgetc(fic_in);
    }

    bstop(bf_out);
}

int main(int argc, char *argv[]) {

    TableOcc_t TableOcc;
    FILE *fichier;
    FILE *fichier_encode;

    fichier = fopen(argv[1], "r");
    /* Construire la table d'occurences */

    for(int i=0;i<256;i++) HuffmanCode[i].lg = 0; // pour initialiser la table de code
    len = 0;

    ConstruireTableOcc(fichier, &TableOcc);
    fclose(fichier);

    /* Initialiser la FAP */
    fap file = InitHuffman(&TableOcc);

    /* Construire l'arbre d'Huffman */
    Arbre ArbreHuffman = ConstruireArbre(file);
    AfficherArbre(ArbreHuffman);

    /* Construire la table de codage */
    ConstruireCode(ArbreHuffman);
    // for(int i=0;i<256;i++){
    //     if(HuffmanCode[i].lg){
    //         printf("%d :\n",i);
    //         for(int j=0;j<HuffmanCode[i].lg;j++){
    //             printf("%d",HuffmanCode[i].code[j]);
    //         }
    //         printf("\n");
    //     }
    // }

    /* Encodage */
    fichier = fopen(argv[1], "r");
    fichier_encode = fopen(argv[2], "w");

    Encoder(fichier, fichier_encode, ArbreHuffman);

    fclose(fichier_encode);
    fclose(fichier);

    return 0;
}