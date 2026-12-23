# Numerical-Methods
Useful scripts used to study numerical methods during the course held at the University of Pisa by professors Claudio Bonati, RIccardo Mannella &amp; Francesco Califano

## - Introduction to the course
- **ran1.f90**: generates pseudo-random numbers uniformly distributed in (0, 1), it combines three *linear congruential generators*, based on recurrences of the form *x_{n+1} = (a x_n + c) % m* and a shuffle table containing 97 values, on each call it selects an entry from the table, returns that value and replaces the entry with a newly generated one;
- ** **:
- **GAMDEV.c**: generates random values from a gamma distributionn with integer shape parameter ia and unit scale, it uses ran1 as its source of uniform random numbers, for ia<6 it uses the direct method, for ia=>6 it switches to a rejection method;
- **integrazione_montecarlo_semplice.c**: uses a function SimpleLCG to generate pseudo-randoms, the mathematical_approach generates x_i uniformly in [a, b] and evaluate f(x_i)=sqrt{1-x^2_i}, averages the values and multiply by the interval lenght, the simulation_approach is a rejection sampling Monte Carlo, it generates a random point (X,Y) inside a rectagle, counts the point as accepted it Y<=f(X) then estimates the integral from the accepted fraction;
- **trapezi.c**: estimates the integral on the interval [1, 2] of x^2 in dx using two methods, the *trapezoidal rule* and *Simpson's rule*;
- **romberg.c**: it implements *Romberg integration method*, based on a routine from Numerical Recipes. This file has no main and requires external implementations of trapzd, polint, and the function being integrated.


## - numerical solution of ODEs &amp; PDEs
- **test.cpp**: approximates the derivative of sin(x) using centered differences, the result can be visualized with **test_visualization.py**;

- **lax.f**: Fortran 77 program to make a parallel between Lax and Lax-Wendroff, starts from a gaussian wave $u(x,0)=exp{-x^2 /2}\*cos(6.3x)$ and then solves advection;
- **lax1.f**: simplified version of the above program containing just Lax method;

- **test2.cpp**: solves the *advection equation du/dt= -c\*du/dx* with a FTCS scheme, the output is then written on a file named output.txt and can be visualised 
- **test3.cpp**: extends the previous experiment to *advection-diffusion du/dt = -du/dx + nu\*d^2u/dx^2* with periodic boundaries implemented, the expected physical behavior is 1) advection transports the wave 2) diffusion smooths it 3) amplitude gradually decreases;
- **burgers_simplified.cpp**: solves the *advection equation du/dt= -c\*du/dx* with a FTCS scheme, the output is then written on a file named input.txt and can be visualised 
- **burgers_correct.cpp**: solves linear *advection-diffusion equation du/dt + c\*du/dx = nu\*d^2u/dx^2*
- **1D_visualization.py**: reads output.txt and plots one curve every 1000 time frames;
- **test_burgers_RK4.cpp**: solve the actual *viscous nonlinear Burgers equation du/dt+u\*du/dx=nu\*d^2u/dx^2*, it uses centered spatial differences and *fouth-order Runge-Kutta*;
- **visualization_w-FFT.py**: animates two panels, one with the evolving spatial wave and another with its FFT amplitude spectrum on a log scale;
- **test2_visualization**: intended to visualize test2.cpp or burgers_simplified.cpp;

## - Markov chain Monte Carlo methods
- **simple-sampling.py**:
- **importance-sampling.py**:

