import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation

# -------------------------------------------------------------
# 1. CARICO I FRAME DAL FILE
# -------------------------------------------------------------

frames = []
frame = []

with open("burgers/output.txt") as f:
    for line in f:
        stripped = line.strip()
        if stripped == "":
            if frame:
                frames.append(np.array(frame))
                frame = []
        else:
            u = float(stripped)
            frame.append(u)

# ultimo frame se manca riga vuota finale
if frame:
    frames.append(np.array(frame))

frames = np.array(frames)

# -------------------------------------------------------------
# 2. DEFINISCO SPAZIO E FREQUENZE FFT
# -------------------------------------------------------------

N = len(frames[0])
L = 2*np.pi
x = np.linspace(0, L, N, endpoint=False)

dx = x[1] - x[0]

# Frequenze fisiche per FFT reale
k = np.fft.rfftfreq(N, d=dx)

# -------------------------------------------------------------
# 3. FIGURA DIVISA IN DUE: ONDA + SPETTRO FFT
# -------------------------------------------------------------

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(8, 8))

# curva spazio-tempo
line_space, = ax1.plot([], [], lw=2, color="blue")
ax1.set_xlim(0, L)
ax1.set_ylim(-2, 2)
ax1.set_title("Evoluzione dell'onda")
ax1.set_xlabel("x")
ax1.set_ylabel("u(x,t)")
ax1.grid(True)

# curva spettro FFT
line_fft, = ax2.plot([], [], lw=2, color="red")
ax2.set_xlim(0, np.max(k))
ax2.set_ylim(1e-6, 1)      # verrà riscalato dinamicamente
ax2.set_title("Spettro in frequenza |Û(k)|")
ax2.set_xlabel("k")
ax2.set_ylabel("|Û(k)|")
#ax2.set_xscale("log")
ax2.set_yscale("log")
ax2.grid(True)

# -------------------------------------------------------------
# 4. FUNZIONI DI ANIMAZIONE
# -------------------------------------------------------------

def init():
    line_space.set_data([], [])
    line_fft.set_data([], [])
    return line_space, line_fft

def animate(n):
    U = frames[n]

    # aggiorno parte spaziale
    line_space.set_data(x, U)
    ax1.set_ylim(np.min(U)*1.2, np.max(U)*1.2)

    # FFT del frame corrente
    U_hat = np.fft.rfft(U)
    amp = np.abs(U_hat)

    # aggiorno spettro FFT
    line_fft.set_data(k, amp)
    ax2.set_ylim(1e-6, np.max(amp)*1.2)

    return line_space, line_fft

# -------------------------------------------------------------
# 5. ANIMAZIONE
# -------------------------------------------------------------

ani = animation.FuncAnimation(
    fig, animate, init_func=init,
    #frames=range(1, 2), interval=20, blit=True
    frames=len(frames), interval=1, blit=True
)

plt.tight_layout()
plt.show()
