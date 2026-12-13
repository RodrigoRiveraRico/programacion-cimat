#ifndef GRABADOR_ISING_HPP
#define GRABADOR_ISING_HPP

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

class GrabadorMatrices {
private:
    std::ofstream archivo;
    uint32_t contadorMatrices = 0;
    uint32_t filas = 0;
    uint32_t cols = 0;
    std::vector<int8_t> bufferFila;
    std::vector<uint32_t> indices; // Guarda el indice de cada matriz en RAM

public:
    GrabadorMatrices() = default;
    GrabadorMatrices(const GrabadorMatrices&) = delete;
    GrabadorMatrices& operator=(const GrabadorMatrices&) = delete;

    bool iniciar(const std::string& nombreArchivo, uint32_t numFilas, uint32_t numCols);
    void guardarEstado(const std::vector<std::vector<int>>& mat, uint32_t indicePaso);
    void finalizar();
    ~GrabadorMatrices();
};

std::string generarNombreArchivo(
    uint32_t L,
    double temperatura,
    int semilla,
    const std::string& prefijo = "ising"
);

bool guardarObservablesBinario(
    const std::string& nombreArchivo,
    const std::vector<double>& temperaturas,
    const std::vector<double>& energias,
    const std::vector<double>& magnetizaciones
);

std::string generarNombreArchivoObservables(
    uint32_t L,
    int semilla,
    const std::string& prefijo = "observables_ising"
);

#endif // GRABADOR_ISING_HPP