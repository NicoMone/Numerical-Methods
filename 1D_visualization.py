import numpy as np
import matplotlib.pyplot as plt

# Parametri del tuo codice C++
N = 314          # Numero di punti spaziali
M = 30000        # Numero di passi temporali
L = 8 * np.pi    # Lunghezza del dominio spaziale
T = 3            # Tempo totale
dx = L / N       # Passo spaziale
dt = T / M       # Passo temporale

# Leggi i dati dal file
with open("output.txt", "r") as file:
    data = file.read().split("\n\n")  # Separa i diversi istanti temporali

# Converti in array numpy: ogni elemento di `data` è un istante temporale
u = []
for block in data:
    if block.strip():  # Salta blocchi vuoti
        u.append([float(val) for val in block.strip().split("\n") if val.strip()])

# Crea gli assi x e t
x = np.linspace(0, L, N)
t = np.linspace(0, T, len(u))

# Plotta alcuni istanti temporali (es. ogni 1000 passi)
plt.figure(figsize=(10, 6))
for k in range(0, len(u), 10000):  # Plotta ogni 1000 passi temporali
    plt.plot(x, u[k], label=f"t = {k * dt:.3f}")
plt.xlabel("x")
plt.ylabel("u(x,t)")
plt.title("Evoluzione temporale di u(x,t)")
plt.legend()
plt.grid(True)
plt.show()