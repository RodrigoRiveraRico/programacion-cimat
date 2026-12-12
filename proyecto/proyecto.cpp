
#include <iostream>
#include <random>
#include <vector>   // Para vector
#include <iomanip>
#include <cmath>
#include <numeric>  // Para accumulate

/**
 * Función auxiliar para calcular promedio de un vector
 */
template <typename T>
double promedio(const std::vector<T>& v) {
    if (v.empty()) return 0.0;
    double suma = std::accumulate(v.begin(), v.end(), 0.0);
    return suma / v.size();
}

/**
 * Función auxiliar linspace de Numpy
 */
std::vector<double> linspace(double inicio, double fin, int num) {
    std::vector<double> resultado;
    if (num <= 0) {
        return resultado;
    }
    if (num == 1) {
        resultado.push_back(inicio);
        return resultado;
    }

    resultado.resize(num);
    double paso = (fin - inicio) / (num - 1);

    for (int i = 0; i < num; ++i) {
        resultado[i] = inicio + i * paso;
    }
    
    // Asegura que el último valor sea exactamente 'fin' evitando errores de redondeo
    resultado[num - 1] = fin; 

    return resultado;
}

/**
 * Estructura que guarda propiedades termodinámicas
 */
struct PropiedadesTermodinamicas{
    double energia = 0.0;
    double magnetizacion = 0.0;
    double magnetizacion_abs = 0.0;
};

/**
 * Clase para red 2D de Ising
 */
class Ising{
private:
    /* 
    static
    Ninguna instancia tiene su propia variable semilla, sino que todas apuntan al mismo espacio de memoria global de la clase.

    constexpr
    Inicialización en tiempo de compilación
    */
    static constexpr unsigned int semilla = 42;

    // Tamaño LxL de la red
    int L;

    // Red
    std::vector<std::vector<int>> red;

    // Generador de números aleatorios
    std::mt19937 gen{semilla};

    // Distribuciones
    std::uniform_int_distribution<int> dist{0, 1};
    std::uniform_int_distribution<int> sitio{0, L-1};
    std::uniform_real_distribution<double> unif{0.0, 1.0};

    /**
     * Monte Carlo Metropolis
     */
    void MC_metropolis(double beta){

        for(int n = 0; n < L*L; n++){

            // Selección aleatoria del sitio
            int x = sitio(gen);
            int y = sitio(gen);

            int spin_val = red[x][y];

            int arriba = (x-1+L) % L;
            int abajo = (x+1) % L;
            int izquierda = (y-1+L) % L;
            int derecha = (y+1) % L;

            // Suma de espines vecinos
            int vecinos_cercanos = red[arriba][y] + red[abajo][y] + 
                                    red[x][izquierda] + red[x][derecha];

            // Variación de energía (J = 1)
            int deltaE = 2 * spin_val * vecinos_cercanos;

            // Criterio de aceptación
            if(deltaE <= 0 || unif(gen) < std::exp(-beta*deltaE)){
                red[x][y] = -spin_val;
            }
        }
    }

    /**
     * Cálculo energía de la red en una configuración
     */
    double energia_red(){
        int suma_total = 0;

        for(int i=0; i<L; i++){
            int arriba = (i-1+L) % L;
            int abajo = (i+1) % L;

            for(int j=0; j<L; j++){
                int izquierda = (j-1+L) % L;
                int derecha = (j+1) % L;

                int vecinos = red[arriba][j] + red[abajo][j] + 
                                red[i][izquierda] + red[i][derecha];

                // Multiplicamos por -red[i][j] y acumulamos
                suma_total += -red[i][j] * vecinos;
            }
        }
        return static_cast<double>(suma_total)/2.0;
    }

    /**
     * Cálculo magnetización de la red en una configuración
     */
    int magnetizacion_red(){
        int total = std::accumulate(red.begin(), red.end(), 0,
            [](int acc_filas, const std::vector<int>& fila) {
                return acc_filas + std::accumulate(fila.begin(), fila.end(), 0);
            }
        );
        return total;
    }

public:

    // Constructor
    Ising(int l) : L(l), red(L, std::vector<int>(L)) {}

    // Configuración inicial de la red
    void config_init(){
        for(auto& fila : red){
            for(auto& spin : fila){
                spin = dist(gen)*2 - 1;
            }
        }
    }

    /**
     * Termalización (equilibrio a T=temp)
     */
    void termalizacion(double temp, int MCS){
        double inv_T = 1.0/temp;

        for(int i=0; i<MCS ; i++){
            MC_metropolis(inv_T);
        }
    }

    void calculo_observables(double temp, int MCS, PropiedadesTermodinamicas& observables){
        double inv_T = 1.0/temp;
        double per_spin = 1.0/static_cast<double>(L*L);

        std::vector<double> energia_v;
        std::vector <int> magnetizacion_v;

        for(int i=0; i<MCS ; i++){
            MC_metropolis(inv_T);

            double E = energia_red();
            energia_v.push_back(E);

            int M = magnetizacion_red();
            magnetizacion_v.push_back(M);
        }

        observables.energia = promedio(energia_v)*per_spin;
        observables.magnetizacion = promedio(magnetizacion_v)*per_spin;
        observables.magnetizacion_abs = fabs(observables.magnetizacion);
    }


    /**
     * Función auxiliar para imprimir el estado de la red
     */
    void printRed(){
        for(const auto& fila : red){
            for(const auto& val : fila){
                std::cout << std::setw(3) << val << " ";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }
};

int main(){

    // Tamaño LxL de la red
    int L = 5;

    // Inicialización instancia Ising
    Ising ising(L);

    // Aquí almacenamos resultados termodinámicos
    PropiedadesTermodinamicas mediciones;

    // Total de puntos
    int n_temp = 100;
    std::vector<double> temp_v = linspace(0.1, 5, n_temp);

    // Aquí guardamos los observables
    std::vector<double> energia_per_spin;
    std::vector<double> magnetizacion_abs_per_spin;

    // Pasos MC para equilibrio
    int eq_steps = 10240;
    
    // Pasos MC para mediciones termodinámicas
    int mc_steps = 10240;

    for(double T : temp_v){

        // Inicialización de la red
        ising.config_init();

        // Se lleva al equilibrio
        ising.termalizacion(T, eq_steps);

        // Cálculo observables
        ising.calculo_observables(T, mc_steps, mediciones);

        // Guardar resultados
        energia_per_spin.push_back(mediciones.energia);
        magnetizacion_abs_per_spin.push_back(mediciones.magnetizacion_abs);
    }

    return 0;
}
