"""
IMPORTANCE SAMPLING
===================
Stima di <O> = integral di O(x) * p(x) dx 
campionando x DIRETTAMENTE da p(x), invece che in modo uniforme.

Stesso problema del programma 'simple sampling':
  p(x) = gaussiana (media 8, sigma 0.5) su [0, 10],  O(x) = x
Valore esatto: <O> = 8.

Campionare p(x) in questo esempio è facile perché è una gaussiana,
l'errore crolla
"""

import numpy as np

# ------------------------- parametri del problema -------------------------
A, B = 0.0, 10.0          # dominio [A, B]
MU, SIGMA = 8.0, 0.5      # gaussiana bersaglio
N = 10_000                # numero di punti casuali (UGUALE al simple sampling)
SEED = 12345              # stesso semiseme del'altro programma


def O(x):
    """Osservabile da mediare."""
    return x


# ---------------------------- importance sampling -------------------------
rng = np.random.default_rng(SEED)

# 1) genero N punti DIRETTAMENTE dalla pdf p(x): una gaussiana di media MU
#    e deviazione standard SIGMA. (In generale questo passo richiede metodi
#    come change of variable, accept/reject o MCMC: Capitoli 2 e 3.)
x = rng.normal(MU, SIGMA, N)
x = x[(x >= A) & (x <= B)]        # tieni solo i punti nel dominio [A, B]

# 2) se i punti sono gia' distribuiti secondo p, la media campionaria di
#    O(x) e' GIA' uno stimatore di <O>_p: nessun peso extra necessario.
valori = O(x)
stima = valori.mean()

# 3) errore statistico: varianza campionaria non distorta (Eq. 1.1.7, 1.1.9)
n = valori.size
var_O = valori.var(ddof=1)
err = np.sqrt(var_O / n)

# -------------------------------- risultati -------------------------------
print("=== IMPORTANCE SAMPLING ===")
print(f"punti generati          : {n}")
print(f"punti nel 'picco utile' : {np.sum(np.abs(x - MU) < 3 * SIGMA)} "
      f"(su {n})")
print(f"stima di <O>            : {stima:.4f}")
print(f"errore statistico       : {err:.4f}")
print(f"valore esatto           : {MU:.4f}")
print()
print("Nota: a parita' di punti generati, l'errore e' molto piu' piccolo")
print("che nel simple sampling: tutti i punti stanno dove p(x) e' grande.")