#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;

inline double Fx(double* u, int i, double dx, double nu, int N)
{
    int ip = (i + 1) % N;
    int im = (i - 1 + N) % N;

    double ux  = (u[ip] - u[im]) / (2.0 * dx);
    double uxx = (u[ip] - 2*u[i] + u[im]) / (dx * dx);

    // verione lineare
    //return - ux + nu * uxx;
    // versione non lineare
    return -u[i] * ux + nu * uxx;
}

int main()
{
    const int N = 100;
    const int M = 4000;

    const double pi = 3.14159265358979323846;
    const double L = 2 * pi;
    const double dx = L / N;

    const double T = 4.0;
    const double dt = T / M;

    const double nu = 0.005; // viscosità

    static double u[N];      // soluzione corrente
    static double u_new[N];  // soluzione al passo successivo

    static double k1[N], k2[N], k3[N], k4[N];
    static double u_tmp[N];

    // funzione iniziale
    int i;
    float P=3.14;
    for (i = 0; i < N; i++){
        u[i] = 0.5 * sin( i * dx);
        //u[i] = 0.0;
        //for (float j = 1.0; j < 10; j++)
            //u[i] = u[i] + sin(j* i * dx)/j ; // somma di armoniche
    }

    ofstream file("output.txt");
    if (!file) return 1;

    for (int step = 0; step < M; step++)
    {
        // === RK4 ===

        // k1 = F(u)
        for (int i = 0; i < N; i++)
            k1[i] = Fx(u, i, dx, nu, N);

        // k2 = F( u + dt/2 * k1 )
        for (int i = 0; i < N; i++)
            u_tmp[i] = u[i] + 0.5 * dt * k1[i];

        for (int i = 0; i < N; i++)
            k2[i] = Fx(u_tmp, i, dx, nu, N);

        // k3 = F( u + dt/2 * k2 )
        for (int i = 0; i < N; i++)
            u_tmp[i] = u[i] + 0.5 * dt * k2[i];

        for (int i = 0; i < N; i++)
            k3[i] = Fx(u_tmp, i, dx, nu, N);

        // k4 = F( u + dt * k3 )
        for (int i = 0; i < N; i++)
            u_tmp[i] = u[i] + dt * k3[i];

        for (int i = 0; i < N; i++)
            k4[i] = Fx(u_tmp, i, dx, nu, N);

        // combinazione finale
        for (int i = 0; i < N; i++)
            u_new[i] = u[i] + (dt/6.0)*(k1[i] + 2*k2[i] + 2*k3[i] + k4[i]);

        // aggiorna soluzione
        for (int i = 0; i < N; i++)
            u[i] = u_new[i];

        // salva su file
        for (int i = 0; i < N; i++) file << u[i] << "\n";
        file << "\n"; 
    }

    file.close();
    cout << "output.txt generato.\n";

    return 0;
}
