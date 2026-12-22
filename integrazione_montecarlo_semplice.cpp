#include<fstream>
#include<iostream>
#include<cmath>
#include<cstdint>
#include <chrono>

using namespace std;

// Usiamo un generatore di numeri casuali lineare congruenziale (LCG) per generare random uniformemente distribuiti
class SimpleLCG{
    private:                                                        // variabili accessibili solo dentro la classe
        const uint32_t a=1664525, c=1013904223, m=4294967295;
        uint32_t seed;                                              // variabile per memorizzare il seed corrente
    public:                                                         // accessibili anche fuori dalla classe
        // Costruttore: inizializza seed con initial_seed (default = 1)
        // lo chiameremo ad inizio nel main per avviare il generatore di numeri casuali
        // nota che i metodi di classe richiedono questo oggetto 'seed' per funzionare, 
        // quindi lo passiamo come riferimento alle funzioni che lo richiedono
        SimpleLCG(uint32_t initial_seed = 1) : seed(initial_seed) {}
        
        // metodo per generare il prossimo numero casuale in [0,1]
        // ad ogni chiama di generate() il seed viene aggiornato e restituito un numero casuale
        double generate(){
            seed = (a * seed + c) % m;
            return static_cast<double> (seed) / m;
        }

        // metodo per generare un numero casuale in [min,max] con uso di generate()
        double generate_in(double min, double max) {
            double rand_val = generate();
            return min + rand_val * ( max - min );
        }
};

// La funzione mathematical_approach calcola l'integrale della funzione f(x) = sqrt(1 - x^2) tra a e b usando un approccio matematico
// ovvero per gli N punti generati calcola la media dei valori della funzione f(x) e moltiplica per (b-a) per ottenere l'integrale
long double mathematical_approach(int N, float a, float b, SimpleLCG& seed){
    
    long double sum = 0, estimate;

    for(int i=0; i<N; i++){
        double x = seed.generate_in(a, b); // genera un numero casuale x tra a e b
        sum += sqrt(1 - x * x); // sommo i valori della funzione f(x) = sqrt(1 - x^2) nell'x random
    }

    estimate = sum / N * (b - a);

    return estimate;
}


// Metodo simulation_approach calcola l'integrale della funzione f(x) = sqrt(1 - x^2) tra a e b usando un approccio di simulazione
// meglio, un 'rejection sampling' approach, dove generiamo punti casuali (x,y) e contiamo quanti cadono sotto la curva della funzione f(x)
long double simulation_approach(int N, float a, float b, SimpleLCG& seed){
    
    double y_max = sqrt(1 - a * a); // calcoliamo il massimo valore della funzione f(x) tra a e b
    // questo serve per definire il range di y per il rejection sampling, il rettangolo dove 'sparare i nostri dardi'
    double accepted_points = 0, estimate;

    for(int i=0; i<N; i++){
        // generiamo un punto casuale (x,y) dove x è tra a e b e y è tra 0 e y_max
        double x = seed.generate_in(a, b);
        double y = seed.generate() * y_max;
        
        double f_di_x = sqrt( 1 - x*x ); // calcoliamo il valore della funzione f(x) = sqrt(1 - x^2) per il nostro x random

        if( y <= f_di_x ) {
            accepted_points += 1;
        }
    }

    estimate = (b-a) * y_max * accepted_points / N; // calcoliamo l'integrale come area del rettangolo (b-a)*y_max moltiplicato per la frazione di punti sotto la curva
    return estimate;
}

//------------------------------------------------------------------------------------------------------------

int main(){

    // mettiamo caso di voler calcolare l'integrale di una funzione [f(x) = sqrt( 1 - x^2 )] tra a=0.2 e b=0.5
    // l'integrale analitico sarebbe I = (arcsin(x)/2 - x*sqrt(1-x^2)/2) tra a e b

    auto start = std::chrono::high_resolution_clock::now();  // Inizio del timer
    float a=0.2, b=0.5; // limiti di integrazione
    long double AI = (asin(b)/2 - b*sqrt(1-b*b)/2) - (asin(a)/2 - a*sqrt(1-a*a)/2); // valore analitico dell'integrale

    SimpleLCG seed(14986); // inizializziamo il generatore con un seed

    int N = 1000000; // numero di punti da generare

    long double IIm = mathematical_approach(N, a, b, seed);
    long double err_m = abs((IIm - AI) / AI) * 100; // calcolo errore percentuale 
    long double IIs = simulation_approach(N, a, b, seed);
    long double err_s = abs((IIs - AI) / AI) * 100; 
    
    cout << "\nanalytical integral value: " << AI <<"\n\n";
    cout << "numerical integral value (mathematical approach): " << IIm <<"\n\n";
    cout << "error (percentage): " << err_m <<"\n\n";
    cout << "numerical integral value (simulation approach): " << IIs <<"\n\n";
    cout << "error (percentage): " << err_s <<"\n\n\n";


    auto end = std::chrono::high_resolution_clock::now();  // Fine del timer
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    cout << "Execution time: " << duration << " milliseconds\n" << endl;

    return 0;
}