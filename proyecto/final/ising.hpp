#ifndef ISING_HPP
#define ISING_HPP

#include <random>
#include <vector>

/**
 * @brief Función auxiliar. Implementación linspace de Numpy
 *
 * Implementación de la función linspace disponible en Numpy.
 * Genera puntos equiespaciados del intervalo [inicio, fin] inclusivo.
 *
 * @param inicio double Inicio del intervalo
 * @param fin double Fin del intervalo
 * @param num int Cantidad de puntos
 * @return std::vector<double>
 */
std::vector<double> linspace(double inicio, double fin, int num);

/**
 * @brief Estructura que guarda propiedades termodinámicas
 */
struct PropiedadesTermodinamicas {
    double energia = 0.0;           /**< Energía del sistema */
    double magnetizacion = 0.0;     /**< Magnetización del sistema */
    double magnetizacion_abs = 0.0; /**< Valor absoluto de la magnetización */
};

/**
 * @brief Clase para red 2D de Ising
 *
 * La red consiste de LxL sitios. En cada sitio hay un spin up (+1) o down (-1).
 */
class Ising {
private:
    static constexpr unsigned int semilla = 42; /**< Semilla para reproducibilidad */

    int L;                                      /**< Tamaño LxL de la red */

    std::vector<std::vector<int>> red;          /**< Red 2D de LxL */

    // Generador de números aleatorios
    std::mt19937 gen{semilla};

    // Distribuciones
    std::uniform_int_distribution<int> dist{0, 1};         /**< Número aleatorio 0 u 1 */
    std::uniform_int_distribution<int> sitio{0, L - 1};    /**< Número aleatorio en el conjunto {0,...,L-1} */
    std::uniform_real_distribution<double> unif{0.0, 1.0}; /**< Número aleatorio en el intervalo [0,1) */

    /**
     * @brief Método Monte Carlo Metrópolis
     *
     * 1) Se elige aleatoriamente un spin en la red para actualizar su estado.
     * 2) Se propone un cambio en la orientación del spin seleccionado.
     * 3) Se determina si el cambio propuesto se acepta o no.
     * La probabilidad de aceptación está relacionada con la variación en la energía del sistema debido al cambio.
     * 4) Se actualiza el estado del spin según la decisión de aceptación.
     * 5) Se repiten los pasos 1 a 4 para una cantidad igual al total de spines.
     *
     * @param beta double 1/k_B T con k_B constante de Boltzmann igual a 1
     */
    void MC_metropolis(double beta);

    /**
     * @brief Cálculo energía de la red en una configuración
     *
     * Para una configuración dada se recorre la red spin por spin calculando la energía considerando a sus vecinos más cercanos.
     * Los vecinos más cercanos son el que está arriba, abajo, izquierda y derecha.
     *
     * @return double Energía total
     */
    double energia_red();

    /**
     * @brief Cálculo magnetización de la red en una configuración
     *
     * Para una configuración dada se recorre la red spin por spin acumulando en una suma el valor de cada spin.
     *
     * @return int Magnetización
     * @note Cada spin vale +1 u -1
     */
    int magnetizacion_red();

    /**
     * @brief Función para calcular la contribución energética de los vecinos más cercanos de un spin
     *
     * Para un spin en el sitio (i,j) los vecinos más cercanos son el que está arriba, abajo, izquierda y derecha.
     * 
     * Condiciones de frontera periódicas : la topología de la red corresponde a un toro.
     *
     * @param i int Fila
     * @param j int Columna
     * @return int Contribución energética de los vecinos más cercanos a un spin
     * @note Cada spin vale +1 u -1
     */
    int vecinos(int i, int j);

public:
    /**
     * @brief Constructor Ising
     * 
     * Se inicializa una instancia Ising.
     * 
     * @param l int Tamaño de la red
     */
    explicit Ising(int l);

    /**
     * @brief Configuración aleatoria de la red
     * 
     * Este método recorre cada sitio de la red y establece de forma aleatoria el estado de cada spin.
     * 
     * Esta configuración equivale a tener una red en fase paramagnética
     */
    void config_init();

    /**
     * @brief Termalización (proceso dinámico mediante el cual el sistema alcanza el equilibrio térmico)
     * 
     * Evolución del sistema aplicando el método Monte Carlo Metrópolis
     * 
     * Para el parámetro beta = 1/(k_B T) se considera 1/k_B como la unidad para simplificar cálculos. k_B es la constante de Boltzmann.
     *
     * @param temp double Temperatura en unidades de energía.
     * @param MCS int Monte Carlo Steps
     */
    void termalizacion(double temp, int MCS);

    /**
     * @brief Cálculo de observables termodinámicos
     *
     * Energía promedio por spin.
     * Magnetización promedio por spin.
     * Valor absoluto magnetización promedio por spin.
     * 
     * Con un sistema ya termalizado se realiza una serie de pasos Monte Carlo para obtener un cojunto de mediciones termodinámicas que se promedian.
     * 
     * Para el parámetro beta = 1/(k_B T) se considera 1/k_B como la unidad para simplificar cálculos. k_B es la constante de Boltzmann.
     *
     * @param temp double Temperatura en unidades de energía.
     * @param MCS int Monte Carlo Steps
     * @param observables Referencia a estructura. Aquí se guardan los observables termodinámicos.
     * @note El cálculo de los observables se debe realizar en un sistema ya termalizado.
     */
    void calculo_observables(double temp, int MCS, PropiedadesTermodinamicas& observables);

    /**
     * @brief Función que simula la evolución del sistema a una temperatura fija (termalización). Crea archivo binario.
     *
     * La simulación se hace partiendo de una red en un estado inicial aleatorio en fase paramagnética.
     * Se realizan 1501 pasos Monte Carlo para evolucionar el sistema.
     * En un archivo binario se guardan snapshots de la red para nueve pasos Monte Carlo.
     *
     * El archivo binario tiene un encabezado con la cantidad de snapshots, y la cantidad de filas (L) y columnas (L) de las redes.
     * Le sigue el bloque de redes.
     * Al final están los pasos Monte Carlo que se corresponde con cada snapshot.
     *
     * Para el parámetro beta = 1/(k_B T) se considera 1/k_B como la unidad para simplificar cálculos. k_B es la constante de Boltzmann.
     * 
     * @param temp double Temperatura en unidades de energía.
     */
    void simular_evolucion(double temp);

    /**
     * @brief Función que mediante simulación obtiene cantidades termodinámicas. Crea archivo binario.
     *
     * Se define una cantidad equiespaciada de puntos de temperatura en el intervalo [0.1, 5] para obtener:
     * energía por spin vs temperatura y magnetización absoluta por spin vs temperatura.
     * 
     * Por cada valor de temperatura: 
     * 1) Se termaliza la red partiendo de una red aleatoria en fase paramagnética.
     * 2) Se calculan los observables termodinámico.
     *
     * El archivo binario se compone de:
     * 1) Cantidad de elementos por vector
     * 2) Nombre del observable: temperatura, energia, magnetizacion
     * 3) Los vectores de forma contigua
     *
     * @param n_temp int Cantidad de puntos de la temperatura.
     * @param eq_steps int Pasos Monte Carlo para la termalización.
     * @param mc_steps int Cantidad de pasos Monte Carlo para el cálculo de observables.
     */
    void simular_observables(int n_temp, int eq_steps, int mc_steps);
};

#endif // ISING_HPP