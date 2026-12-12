#ifndef HISTOGRAMA_H
#define HISTOGRAMA_H
#include <stdio.h>
#include <stdlib.h>

#define LARGURA_MAX 60   /* maior barra: no maximo 60 asteriscos */

/*
 Desenha o histograma de v[0..n-1] no terminal.
 O intervalo [min, max+1) e dividido em 'classes' faixas de mesma largura;
 cada faixa mostra [inferior, superior) e uma barra de '*' proporcional a contagem.
*/
static void histograma(const int *v, int n, int classes){
    if (n <= 0 || classes <= 0) return;

    int min = v[0], max = v[0];
    for (int k = 1; k < n; k++){
        if (v[k] < min) min = v[k];
        if (v[k] > max) max = v[k];
    }
    long long faixa = (long long)max - min + 1;      /* tamanho do intervalo [min, max+1) */

    long *cont = (long*) calloc(classes, sizeof(long));
    if (!cont){ puts("Sem memoria."); exit(1); }

    for (int k = 0; k < n; k++){
        int c = (int)(((long long)v[k] - min) * classes / faixa);
        cont[c]++;                                    /* c fica em [0, classes-1] */
    }

    long maior = 0;
    for (int c = 0; c < classes; c++) if (cont[c] > maior) maior = cont[c];

    for (int c = 0; c < classes; c++){
        long long ini = min + (faixa * c       + classes - 1) / classes;   /* teto */
        long long fim = min + (faixa * (c + 1) + classes - 1) / classes;
        int estrelas = (int)((double)cont[c] * LARGURA_MAX / maior + 0.5);
        if (cont[c] > 0 && estrelas == 0) estrelas = 1;
        printf("[%10lld, %10lld) |", ini, fim);
        for (int s = 0; s < estrelas; s++) putchar('*');
        printf(" %ld\n", cont[c]);
    }
    free(cont);
}
#endif