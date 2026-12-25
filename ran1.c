#include <stdio.h>

#define M1 259200L
#define IA1 7141L
#define IC1 54773L
#define M2 134456L
#define IA2 8121L
#define IC2 28411L
#define M3 243000L
#define IA3 4561L
#define IC3 51349L
#define NTAB 97
#define RM1 3.8580247e-6
#define RM2 7.4373773e-6

/* Stato interno: conserva i valori tra una chiamata e l'altra. */
static int inizializzato = 0;
static long ix1 = 0;
static long ix2 = 0;
static long ix3 = 0;
static double r[NTAB];

double ran1(long *seed) {
    int j;
    double risultato;

    /* Seed negativo oppure prima chiamata: inizializzazione. */
    if (*seed < 0 || !inizializzato) {
        inizializzato = 1;

        ix1 = (IC1 - *seed) % M1;
        ix1 = (IA1 * ix1 + IC1) % M1;
        ix2 = ix1 % M2;
        ix1 = (IA1 * ix1 + IC1) % M1;
        ix3 = ix1 % M3;

        /* Riempie la tabella di 97 valori. */
        for (j = 0; j < NTAB; j++) {
            ix1 = (IA1 * ix1 + IC1) % M1;
            ix2 = (IA2 * ix2 + IC2) % M2;
            r[j] = ((double)ix1 + (double)ix2 * RM2) * RM1;
        }

        *seed = 1;
    }

    /* Aggiornamento dei tre generatori congruenziali. */
    ix1 = (IA1 * ix1 + IC1) % M1;
    ix2 = (IA2 * ix2 + IC2) % M2;
    ix3 = (IA3 * ix3 + IC3) % M3;

    /* In C gli indici partono da 0: j = 0 ... 96. */
    j = (NTAB * ix3) / M3;
    if (j < 0 || j >= NTAB) {
        fprintf(stderr, "Errore in ran1: indice fuori intervallo\n");
        return -1.0;
    }

    /* Restituisco il vecchio valore e poi lo sostituisco. */
    risultato = r[j];
    r[j] = ((double)ix1 + (double)ix2 * RM2) * RM1;

    return risultato;
}

int main(void) {
    long seed = -1; /* Seed negativo: inizializzazione. */
    int i;

    for (i = 0; i < 10; i++) {
        printf("%f\n", ran1(&seed));
    }

    return 0;
}