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

struct code_char HuffmanCode[256];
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
    printf("Programme (ConstruireArbre)\n");
    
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

void ConstruireCode(Arbre huff){
    if(!huff->fd && !huff->fg){
        HuffmanCode[huff->etiq].lg = len+1;
        for(int i=0;i<=len;i++){
            HuffmanCode[huff->etiq].code[i] = tmp[i];
        }
        return;
    }
    len++;
    if(huff->fg){
        printf("g");
        tmp[len-1] = 1;
        ConstruireCode(huff->fg);
        len--;
    }
    if(huff->fd){
        printf("d");
        tmp[len-1] = 0;
        ConstruireCode(huff->fd);
    }
}

void Encoder(FILE *fic_in, FILE *fic_out, Arbre ArbreHuffman) {
    /* A COMPLETER */
    printf("Programme non realise (Encoder)\n");
}

int main(int argc, char *argv[]) {

    TableOcc_t TableOcc;
    FILE *fichier;
    // FILE *fichier_encode;

    fichier = fopen(argv[1], "r");
    /* Construire la table d'occurences */
    ConstruireTableOcc(fichier, &TableOcc);
    fclose(fichier);

    /* Initialiser la FAP */
    fap file = InitHuffman(&TableOcc);

    /* Construire l'arbre d'Huffman */
    Arbre ArbreHuffman = ConstruireArbre(file);
    AfficherArbre(ArbreHuffman);

    /* Construire la table de codage */
    cod *codec = init_codeHuff();
    ConstruireCode(ArbreHuffman,codec);
    for(int i =256;i<256;i++){
        printf("res %d\n",codec[i].lg);
    }

     /* Encodage */
    // fichier = fopen(argv[1], "r");
    // fichier_encode = fopen(argv[2], "w");

    // Encoder(fichier, fichier_encode, ArbreHuffman);

    // fclose(fichier_encode);
    // fclose(fichier);

    return 0;
}
