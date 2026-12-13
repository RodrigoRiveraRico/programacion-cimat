#include <iostream>
#include <iomanip>  // Para fixed y setprecision

#include "ising.hpp"

/*
g++ -std=c++17 -O2 ising_evolucion.cpp ising.cpp grabador_ising.cpp -o ising_evolucion & ising_evolucion
*/

int main(){

    std::cout << "\n>>> Simulacion Evolucion Modelo de Ising 2D\n";

    // Red de LxL
    int L = 800;

    std::cout << ">>> Consideramos constante de Boltzmann k_B = 1 \n"
    << ">>> Consideramos energia de interaccion J = 1 \n"
    << ">>> Temperatura critica teorica T_c = 2.269 \n";

    std::cout << "\n>>> Tamanio de la red : " << L << " x " << L << "\n";

    std::cout << std::fixed << std::setprecision(2);


    double temp_baja = 2.1; /**< Temperatura por debajo de la crítica */

    Ising ising_frio(L);

    std::cout << "\n>>> Iniciar simulacion para T = " << temp_baja << "  ... \n";
    
    ising_frio.simular_evolucion(temp_baja);
    

    double temp_alta = 4.0; /**< Temperatura por arriba de la crítica */
    
    Ising ising_caliente(L);
    
    std::cout << "\n>>> Iniciar simulacion para T = " << temp_alta << "  ... \n";
    
    ising_caliente.simular_evolucion(temp_alta);


    std::cout << "\n>>> Programa finalizado\n";

    return 0;
}