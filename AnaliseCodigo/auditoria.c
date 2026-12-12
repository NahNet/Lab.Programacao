/*
 Auditoria da funcao randn (aula de 23/11) - Trabalho Individual, AP03 extra.
 Compilar: gcc -Wall -O2 auditoria.c -o auditoria -lm
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "histograma.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define N 100000
#define CLASSES 10

/* ---------- geradores (mesma assinatura de rand) ---------- */
int soma12(void){
    double s = 0.0;
    for (int k = 0; k < 12; k++)
        s += rand() / (RAND_MAX + 1.0);
    return (int)(s / 12.0 * RAND_MAX);
}

int randn(void){                       /* identica a da aula (Box-Muller) */
    static int tem_reserva = 0;
    static double reserva;
    double z;
    if (tem_reserva){ tem_reserva = 0; z = reserva; }
    else {
        double u1, u2, r, ang;
        do { u1 = rand() / (RAND_MAX + 1.0); } while (u1 <= 0.0);
        u2 = rand() / (RAND_MAX + 1.0);
        r = sqrt(-2.0 * log(u1));
        ang = 2.0 * M_PI * u2;
        z = r * cos(ang);
        reserva = r * sin(ang);
        tem_reserva = 1;
    }
    double v = RAND_MAX / 2.0 + z * (RAND_MAX / 6.0);
    if (v < 0) v = 0;
    if (v > RAND_MAX) v = RAND_MAX;
    return (int) v;
}

/* /// preencherVetor /// */

/* ORIGINAL da aula: o operador % q destroi a forma da distribuicao */
void preencherVetorOriginal(int *const p, int pos_inicial, int t, int i, int q, int (*fg)()){
    for (int k = pos_inicial; k < t; k++)
        *(p+k) = i + fg() % q;
}

/* CORRIGIDA: reescala [0, RAND_MAX] -> [0, q) de forma linear (preserva a forma) */
void preencherVetorCorrigido(int *const p, int pos_inicial, int t, int i, int q, int (*fg)()){
    for (int k = pos_inicial; k < t; k++)
        *(p+k) = i + (int)((double)fg() / ((double)RAND_MAX + 1.0) * q);
}

/* gera N valores direto do gerador (sem preencherVetor) e desenha */
static void testarGerador(const char *nome, int (*fg)(void)){
    int *v = malloc(N * sizeof(int));
    for (int k = 0; k < N; k++) v[k] = fg();
    printf("\n== %s (N=%d, %d classes) ==\n", nome, N, CLASSES);
    histograma(v, N, CLASSES);
    free(v);
}

static void testarPreenchimento(const char *nome,
        void (*pv)(int *const, int, int, int, int, int (*)()), int (*fg)()){
    int *v = malloc(N * sizeof(int));
    pv(v, 0, N, 0, 10, fg);               /* mesmos parametros do main da aula: i=0, q=10 */
    printf("\n== %s (N=%d, %d classes) ==\n", nome, N, CLASSES);
    histograma(v, N, CLASSES);
    free(v);
}

int main(void){
    srand(12345);
    testarGerador("TESTE 1: rand() - esperado PLANO", rand);
    testarGerador("TESTE 2: soma12() - esperado SINO", soma12);
    testarGerador("TESTE 3: randn() direto - sino?", randn);
    testarPreenchimento("AUDITORIA: vetor do main ORIGINAL (randn, %q)", preencherVetorOriginal, randn);
    testarPreenchimento("CORRIGIDO: vetor do main (randn, reescala)",   preencherVetorCorrigido, randn);
    testarPreenchimento("CHECAGEM: corrigido com rand() - deve ser plano", preencherVetorCorrigido, rand);
    return 0;
}