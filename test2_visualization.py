import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation

# carica i 'frame' dal file
frames = []
frame = []

with open("output.txt") as f:
    for line in f:
        stripped = line.strip()
        if stripped == "":
            if frame:
                frames.append(np.array(frame))
                frame = []
        else:
            u = float(stripped)
            frame.append(u)

# ultimo frame, se manca riga vuota finale
if frame:
    frames.append(np.array(frame))

N = len(frames[0])
# per burgers_simple.cpp, L = 2*pi, quindi x va da 0 a 2*pi
#x = np.linspace(0, 2*np.pi, N) 
# per burgers_v2.cpp, L = 8*pi, quindi x va da 0 a 8*pi
x = np.linspace(0, 8*np.pi, N)

fig, ax = plt.subplots()
line, = ax.plot([], [])

def init():
    #ax.set_xlim(0, 2*np.pi)
    ax.set_xlim(0, 8*np.pi)
    ax.set_ylim(-1.5, 1.5)
    return line,

def animate(k):
    line.set_data(x, frames[k])
    return line,

ani = animation.FuncAnimation(
    fig, animate, init_func=init, frames=len(frames),
    interval=5, blit=True
)

plt.show()
