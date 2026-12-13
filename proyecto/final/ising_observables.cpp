#include <iostream>
#include <vector>

#include "ising.hpp"

/*
g++ -std=c++17 -O2 -static ising_observables.cpp ising.cpp grabador_ising.cpp -o ising_observables & ising_observables
*/

int main(){

    std::cout << "\n>>> Simulacion Observables Modelo de Ising 2D\n";

    std::cout << ">>> Consideramos constante de Boltzmann k_B = 1 \n"
    << ">>> Consideramos energia de interaccion J = 1 \n"
    << ">>> Temperatura critica teorica T_c = 2.269 \n";


    // Pasos MC para equilibrio
    int eq_steps = 10240;
    
    // Pasos MC para mediciones termodinámicas
    int mc_steps = 10240;

    std::cout << "\n>>> " << eq_steps << " pasos Monte Carlo para termalizacion\n";
    std::cout << ">>> " << mc_steps << " pasos Monte Carlo para mediciones termodinamicas\n";


    // Total de puntos
    int n_temp = 100;

    std::cout << ">>> Total de puntos temperatura a evaluar : " << n_temp << "\n";

    // Repetir para distintos tamaños de red LxL
    std::vector<int> sizes{4, 8, 16, 30, 70, 100};
    for(int L : sizes){

        // Inicialización instancia Ising
        Ising ising(L);

        std::cout << "\n>>> Inicar simulacion  ...  " << "Tamanio de la red : " << L << " x " << L << "\n";
        ising.simular_observables(n_temp, eq_steps, mc_steps);

    }

    std::cout << "\n>>> Programa finalizado\n";

    return 0;
}