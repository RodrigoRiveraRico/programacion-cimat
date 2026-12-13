#include "ising.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>

#include "grabador_ising.hpp"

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

Ising::Ising(int l) : L(l), red(L, std::vector<int>(L)) {}

void Ising::MC_metropolis(double beta) {
    
    // Repetir L^2 veces
    for (int n = 0; n < L * L; n++) {
        
        // Selección aleatoria del sitio
        int x = sitio(gen);
        int y = sitio(gen);

        // Valor del spin en el sitio
        int spin_val = red[x][y];

        // Variación de energía (J = 1)
        int deltaE = 2 * spin_val * vecinos(x, y);

        // Criterio de aceptación
        if (deltaE <= 0 || unif(gen) < std::exp(-beta * deltaE)) {
            red[x][y] = -spin_val;
        }
    }
}

double Ising::energia_red() {
    long long suma_total = 0;

    // Recorremos la red spin por spin
    for (int i = 0; i < L; i++) {
        for (int j = 0; j < L; j++) {
            // Multiplicamos por -red[i][j] y acumulamos
            // (J = 1)
            suma_total += -red[i][j] * vecinos(i, j);
        }
    }
    // Dividir entre 2 para no considerar duplicados
    return static_cast<double>(suma_total) / 2.0;
}

int Ising::magnetizacion_red() {
    int total = std::accumulate(red.begin(), red.end(), 0,
        [](int acc_filas, const std::vector<int>& fila) {
            return acc_filas + std::accumulate(fila.begin(), fila.end(), 0);
        }
    );
    return total;
}

int Ising::vecinos(int i, int j) {
    int arriba = (i - 1 + L) % L;
    int abajo = (i + 1) % L;
    int izquierda = (j - 1 + L) % L;
    int derecha = (j + 1) % L;

    return red[arriba][j] + red[abajo][j] + red[i][izquierda] + red[i][derecha];
}

void Ising::config_init() {
    for (auto& fila : red) {
        for (auto& spin : fila) {
            // Valor de spin +1 u -1
            spin = dist(gen) * 2 - 1;
        }
    }
}

void Ising::termalizacion(double temp, int MCS) {
    // (k_B = 1)
    double beta = 1.0 / temp;

    // Realizar Monte Carlo Metrópolis una cantidad MCS
    for (int i = 0; i < MCS; i++) {
        MC_metropolis(beta);
    }
}

void Ising::calculo_observables(double temp, int MCS, PropiedadesTermodinamicas& observables) {
    // (k_B = 1)
    double beta = 1.0 / temp;

    // (Total de spines)^{-1}
    double per_spin = 1.0 / static_cast<double>(L * L);

    double suma_E = 0.0;
    double suma_M = 0.0;
    double suma_abs_M = 0.0;

    for (int i = 0; i < MCS; i++) {
        MC_metropolis(beta);

        double E = energia_red();
        suma_E += E;

        int M = magnetizacion_red();
        suma_M += M;
        suma_abs_M += std::abs(M);
    }

    observables.energia = (suma_E / MCS) * per_spin;
    observables.magnetizacion = (suma_M / MCS) * per_spin;
    observables.magnetizacion_abs = (suma_abs_M / MCS) * per_spin;
}

void Ising::simular_evolucion(double temp) {
    const int MCS = 1501;

    // Construimos el nombre dinámico: "ising_L100_T4.00_seed42.bin"
    std::string nombreArchivo = generarNombreArchivo(L, temp, semilla);

    double beta = 1.0 / temp;

    GrabadorMatrices grabador;
    if (!grabador.iniciar(nombreArchivo, L, L)) {
        std::cerr << "Error al crear: " << nombreArchivo << "\n";
        return;
    }

    // Guardar estado inicial
    config_init();
    grabador.guardarEstado(red, 0);

    for (int i = 0; i < MCS; i++) {
        MC_metropolis(beta);

        if (i == 1 || i == 5 || i == 10 || i == 40 || i == 100 || i == 500 || i == 1000 || i == 1500) {
            // Guardamos la instantánea actual en disco
            grabador.guardarEstado(red, i);
        }
    }
    // Cierra y actualiza el conteo total
    grabador.finalizar();
    std::cout << "Guardado en: " << nombreArchivo << "\n";
}

void Ising::simular_observables(int n_temp, int eq_steps, int mc_steps) {
    std::string nombreArchivo = generarNombreArchivoObservables(L, semilla);

    // Aquí almacenamos resultados termodinámicos
    PropiedadesTermodinamicas mediciones;

    // Aquí guardamos los observables
    std::vector<double> energia_per_spin;
    std::vector<double> magnetizacion_abs_per_spin;

    // Dominio temperatura
    std::vector<double> temp_v = linspace(0.1, 5, n_temp);

    // Ciclo sobre cada valor de temperatura
    for (double T : temp_v) {

        // Inicialización de la red
        config_init();

        // Se lleva al equilibrio
        termalizacion(T, eq_steps);

        // Cálculo observables
        calculo_observables(T, mc_steps, mediciones);

        // Guardar resultados
        energia_per_spin.push_back(mediciones.energia);
        magnetizacion_abs_per_spin.push_back(mediciones.magnetizacion_abs);
    }

    if (guardarObservablesBinario(nombreArchivo, temp_v, energia_per_spin, magnetizacion_abs_per_spin)) {
        std::cout << "Observables guardados correctamente en: " << nombreArchivo << "\n";
    }
}