#include <iostream>
#include <fstream>
#include <cmath>

// EQUAZIONE DEL TIPO:   du/dt + c * du/dx = d^2u/dx^2
// c=1 velocità di propagazione, du/dx termine di propagazione (c'era anche in burgers_simplified)
// v viscosità cinematica, coefficiente di diffusione, d^2u/dx^2 termine di diffusione

using namespace std;
const int N = 314; // discretizzazione dello spazio

// Derivata prima / differenze finite centrate / condizioni al contorno periodiche
inline double derivata_prima(double ff[][N], int k, int i, double dx, int N){
    int ip = (i + 1) % N;          
    int im = (i - 1 + N) % N;      

    return (ff[k][ip] - ff[k][im]) / (2.0 * dx);
}

// Derivata seconda / differenze finite / condizioni al contorno periodiche
inline double derivata_seconda(double ff[][N], int k, int i, double dx, int N){
    int ip = (i + 1) % N;
    int im = (i - 1 + N) % N;

    return (ff[k][ip] - 2.0 * ff[k][i] + ff[k][im]) / (dx * dx);
}

// Avanzamento nel tempo
inline double forward_time(double u, double dudx, double dt, double c ){
    return u + dt * dudx;
    // il - per il termine du/dx è stato incluso nella chiamata della funzione
}

int main()  {
    const int M = 30000; // discretizzazione del tempo
    const double pi = 3.14159265358979323846;
    
    static double ff[M][N];
    const double L = 8*pi, dx= L / N; // dominio spaziale 
    const double T = 3, dt= T / M; // dominio temporale
    double v = 0.01; // viscosità cinematica, coefficiente di diffusione
    double c = 2.0; // velocità di propagazione

    // stabilità numerica: dt <= dx^2 / (2*v) per la diffusione, dt <= dx / c per la convezione
    // dt=0.00001; dx=0.02; v=2.31; c=1.0

    // CONDIZIONE INIZIALE: caricamento del vettore ff[0][j] con i valori iniziali della funzione u(x, t=0)
    for(int j=0; j<N; j++){        
        //ff[0][j] = 3*cos( 2* j * dx ) + sin(15* j * dx +2.4) + sin( 4 * j * dx -1) / 2 + 0.5*sin(7* j * dx +1.5);
        ff[0][j] = sin( 3* j * dx );
    }
    
    // AVANZAMENTO TEMPORALE: ciclo sui passi temporali, aggiornamento del vettore ff[k][j] ad ogni passo
    for (int k = 1; k < M; k++){
        for (int i = 0; i < N; i++){
            double ksucc = (-c*derivata_prima(ff, k-1, i, dx, N) + v*derivata_seconda(ff, k-1, i, dx, N));
            ff[k][i] = forward_time(ff[k-1][i], ksucc, dt, 1.0);
        }
    }
 
    // SALVATAGGIO SU FILE, per visualizzazione in python
    ofstream file("output.txt");
    if (!file) {
        cout << "Errore apertura file!\n";
        return 1;
    }

    for (int k = 0; k < M; ++k) {
        for (int i = 0; i < N; ++i) {
            file << ff[k][i] << "\n";
        }
        file << "\n";   
    }

    // Ogni riga rappresenta il valore di u in un 
    // punto spaziale x_i​ a un tempo t_k​. 
    // Le righe vuote separano i diversi istanti temporali

    file.close();
    cout << "File output.txt generato!\n";

    return 0;
}