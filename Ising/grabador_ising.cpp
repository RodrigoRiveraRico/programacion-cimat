#include "grabador_ising.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

bool GrabadorMatrices::iniciar(const std::string& nombreArchivo, uint32_t numFilas, uint32_t numCols) {
    if (archivo.is_open()) {
        finalizar();
    }

    archivo.open(nombreArchivo, std::ios::binary);
    if (!archivo.is_open()) {
        return false;
    }

    filas = numFilas;
    cols = numCols;
    contadorMatrices = 0;
    bufferFila.resize(cols);
    indices.clear();

    // Encabezado inicial (12 bytes)
    archivo.write(reinterpret_cast<const char*>(&contadorMatrices), sizeof(contadorMatrices));
    archivo.write(reinterpret_cast<const char*>(&filas), sizeof(filas));
    archivo.write(reinterpret_cast<const char*>(&cols), sizeof(cols));

    return true;
}

void GrabadorMatrices::guardarEstado(const std::vector<std::vector<int>>& mat, uint32_t indicePaso) {
    if (!archivo.is_open()) return;

    for (uint32_t i = 0; i < filas; ++i) {
        for (uint32_t j = 0; j < cols; ++j) {
            bufferFila[j] = static_cast<int8_t>(mat[i][j]);
        }
        archivo.write(reinterpret_cast<const char*>(bufferFila.data()), cols * sizeof(int8_t));
    }

    indices.push_back(indicePaso);
    contadorMatrices++;
}

void GrabadorMatrices::finalizar() {
    if (!archivo.is_open()) return;

    // 1. Escribir la tabla de indices al final del bloque de matrices
    if (!indices.empty()) {
        archivo.write(reinterpret_cast<const char*>(indices.data()), indices.size() * sizeof(uint32_t));
    }

    // 2. Regresar al byte 0 para actualizar la cantidad total de matrices
    archivo.seekp(0, std::ios::beg);
    archivo.write(reinterpret_cast<const char*>(&contadorMatrices), sizeof(contadorMatrices));

    archivo.close();
}

GrabadorMatrices::~GrabadorMatrices() {
    finalizar();
}

std::string generarNombreArchivo(uint32_t L, double temperatura, int semilla, const std::string& prefijo) {
    std::ostringstream oss;

    // Ejemplo de salida: "ising_L064_T2.27_seed42.bin"
    oss << prefijo
        << "_L" << std::setw(3) << std::setfill('0') << L
        << "_T" << std::fixed << std::setprecision(2) << temperatura
        << "_seed" << semilla
        << ".bin";

    return oss.str();
}

bool guardarObservablesBinario(
    const std::string& nombreArchivo,
    const std::vector<double>& temperaturas,
    const std::vector<double>& energias,
    const std::vector<double>& magnetizaciones
) {
    if (temperaturas.size() != energias.size() || temperaturas.size() != magnetizaciones.size()) {
        std::cerr << "Error: Los tres vectores deben tener el mismo tamanio.\n";
        return false;
    }

    std::ofstream archivo(nombreArchivo, std::ios::binary);
    if (!archivo.is_open()) {
        return false;
    }

    // 1. Escribir la cantidad de elementos por vector
    uint32_t numElementos = static_cast<uint32_t>(temperaturas.size());
    archivo.write(reinterpret_cast<const char*>(&numElementos), sizeof(numElementos));

    // 2. Escribir la correspondencia (longitud del texto + caracteres)
    std::string correspondencia = "temperatura,energia,magnetizacion";
    uint32_t longTexto = static_cast<uint32_t>(correspondencia.size());

    archivo.write(reinterpret_cast<const char*>(&longTexto), sizeof(longTexto));
    archivo.write(correspondencia.data(), longTexto);

    // 3. Escribir los tres vectores de forma contigua
    if (numElementos > 0) {
        size_t bytesPorVector = numElementos * sizeof(double);
        archivo.write(reinterpret_cast<const char*>(temperaturas.data()), bytesPorVector);
        archivo.write(reinterpret_cast<const char*>(energias.data()), bytesPorVector);
        archivo.write(reinterpret_cast<const char*>(magnetizaciones.data()), bytesPorVector);
    }

    archivo.close();
    return true;
}

std::string generarNombreArchivoObservables(uint32_t L, int semilla, const std::string& prefijo) {
    std::ostringstream oss;

    // Ejemplo de salida: "observables_ising_L064_seed42.bin"
    oss << prefijo
        << "_L" << std::setw(3) << std::setfill('0') << L
        << "_seed" << semilla
        << ".bin";

    return oss.str();
}