#include <stdio.h>

#define IM1 2147483563L
#define IM2 2147483399L
#define IA1 40014L
#define IA2 40692L
#define IQ1 53668L
#define IQ2 52774L
#define IR1 12211L
#define IR2 3791L
#define NTAB 32
#define NDIV (1 + (IM1 - 1) / NTAB)
#define RNMX (1.0 - 1.2e-7)

/* Stato interno: non modificarlo tra una chiamata e l'altra. */
static long secondo_seed = 123456789L;
static long valore_mischiato = 0;
static long tabella[NTAB];

/* Calcola (a * x) % m senza overflow, con il metodo di Schrage. */
static void avanza(long *x, long a, long q, long r, long m) {
    long k = *x / q;
    *x = a * (*x - k * q) - k * r;
    if (*x < 0) {
        *x += m;
    }
}

double ran2(long *seed) {
    int j;
    double valore;

    /* Alla prima chiamata usa un seed negativo per inizializzare. */
    if (*seed <= 0) {
        if (*seed == 0) {
            *seed = 1;
        } else {
            *seed = -(*seed);
        }

        secondo_seed = *seed;

        /* Riempie la tabella dopo alcuni passi di riscaldamento. */
        for (j = NTAB + 7; j >= 0; j--) {
            avanza(seed, IA1, IQ1, IR1, IM1);
            if (j < NTAB) {
                tabella[j] = *seed;
            }
        }
        valore_mischiato = tabella[0];
    }

    /* I due generatori congruenziali lineari. */
    avanza(seed, IA1, IQ1, IR1, IM1);
    avanza(&secondo_seed, IA2, IQ2, IR2, IM2);

    /* Shuffle di Bays-Durham e combinazione dei due generatori. */
    j = valore_mischiato / NDIV;
    valore_mischiato = tabella[j] - secondo_seed;
    tabella[j] = *seed;
    if (valore_mischiato < 1) {
        valore_mischiato += IM1 - 1;
    }

    valore = valore_mischiato / (double)IM1;
    if (valore > RNMX) {
        return RNMX;
    }
    return valore;
}

int main(void) {
    long seed = -1; /* Seed negativo: inizializzazione. */
    int i;

    for (i = 0; i < 10; i++) {
        printf("%f\n", ran2(&seed));
    }

    return 0;
}