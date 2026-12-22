"""
SIMPLE SAMPLING (campionamento semplice / uniforme)
====================================================
Stima di <O> = integral di O(x) * p(x) dx 
campionando x in modo UNIFORME.

Problema didattico :
  p(x) = gaussiana molto concentrata (media 8, sigma 0.5) su [0, 10]
  O(x) = x
Valore esatto: <O> = 8 (media della gaussiana).

Con il campionamento uniforme quasi tutti i punti cadono dove p(x) ~= 0:
il risultato e' rumore, con un errore enorme. Esegui piu' volte per vederlo.
"""

import numpy as np

# ------------------------- parametri del problema -------------------------
A, B = 0.0, 10.0          # dominio [A, B], volume V = B - A
MU, SIGMA = 8.0, 0.5      # gaussiana bersaglio: molto piccata
N = 10_000                # numero di punti casuali
SEED = 12345              # semiseme riproducibile (cambia per vederlo fluttuare)


def p(x):
    """Densita' di probabilita' bersaglio (gaussiana non normalizzata va bene
    qui perche' la normalizziamo sotto)."""
    return np.exp(-0.5 * ((x - MU) / SIGMA) ** 2)


# normalizzazione numerica di p(x) su [A, B] 
# (griglia fitta, regola dei rettangoli sufficiente)
_grid = np.linspace(A, B, 200_001)
Z = p(_grid).sum() * (_grid[1] - _grid[0])


def p_norm(x):
    """p(x) normalizzata: integral su [A,B] = 1."""
    return p(x) / Z


def O(x):
    """Osservabile da mediare."""
    return x


# ------------------------------ simple sampling ---------------------------
rng = np.random.default_rng(SEED)

# 1) genero N punti Uniformi in [A, B]
x = rng.uniform(A, B, N)

# 2) riscrivo l'integrale come media rispetto alla pdf uniforme 1/V:
#    <O>_p = integral O p dx = V * <O * p>_uniforme   (Eq. 2.2.3 dispense)
V = B - A
weights = O(x) * p_norm(x)      # quantita' che mediamo
stima = V * weights.mean()

# 3) errore statistico: varianza campionaria NON distorta (Eq. 1.1.7 e 1.1.9)
var_pesi = weights.var(ddof=1)          # stima non distorta di sigma^2
err = V * np.sqrt(var_pesi / N)         # errore su <O>

# -------------------------------- risultati -------------------------------
print("=== SIMPLE SAMPLING ===")
print(f"punti generati          : {N}")
print(f"punti nel 'picco utile' : {np.sum(np.abs(x - MU) < 3 * SIGMA)} "
      f"(su {N})")
print(f"stima di <O>            : {stima:.4f}")
print(f"errore statistico       : {err:.4f}")
print(f"valore esatto           : {MU:.4f}")
print()
print("Nota: con p piccata su dominio grande, quasi nessun punto uniforme")
print("cade nella regione importante -> stima dominata dal rumore.")