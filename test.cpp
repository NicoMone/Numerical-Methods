#include<iostream>
#include<fstream>
#include<cmath>
 
using namespace std;
 

void DERIVATA(double* F,double* Fprime, int N, double dx){
                                                                    // ho passato alla routine la funzione F=sin(x)
for(int i=1; i<N; i++){
    Fprime[i] = (F[i+1]-F[i-1])/(2*dx);
}

Fprime[0] = Fprime[1];                                              // gestione estremi
Fprime[N-1] = Fprime[N-2];

                                                                    // non serve il return Fprime, l'ho già caricato
}
 


int main (){

    const int N = 10000;
    const double pi = 3.14159265358979323846;
    float XX[N];
    double ff[N], f1[N];                                            // andremo a usare ff come funzione ed f1 
                                                                    // come sua derivata 
    double L = 2*pi, dx;
    dx = L / N;
                                                                    // carichiamo il segmento 2pi diviso in dx 
                                                                    // in modo da avere delle ascisse 
    for(int i=1; i<N; i++){
        XX[i] = i * dx;
        ff[i] = sin(XX[i]);
    }
    
                                                                    // qui chiamo la funzione
    DERIVATA(ff, f1, N, dx); // <----------------------------------
    
                                                                    // ?? Scrittura su file
    ofstream file("output.txt");                                    // crea/apre il file
    
    if(!file) {                                                     // controllo apertura
        cout << "Errore nell'apertura del file!" << endl;
        return 1;
    }
    
    for(int i = 0; i < N; i++) {
    file << XX[i] << "\t" << ff[i] << "\t" << f1[i] << "\n";
    }
    
    file.close(); // chiude il file
    cout << "Dati salvati correttamente in output.txt" << endl;
    
    return 0;
}