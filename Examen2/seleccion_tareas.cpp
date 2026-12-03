#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Estructura para representar cada tarea
struct Tarea {
    int id;     // Identificador opcional para rastrear la tarea original
    int inicio;
    int fin;
};

// Función comparadora para ordenar las tareas por su tiempo de finalización
bool compararPorFin(const Tarea& a, const Tarea& b) {
    return a.fin < b.fin;
}

// Algoritmo voraz para seleccionar el máximo número de tareas compatibles
vector<Tarea> seleccionarTareasCompatibles(vector<Tarea>& tareas) {
    vector<Tarea> seleccionadas;
    
    // Si no hay tareas, devolvemos un vector vacío
    if (tareas.empty()) {
        return seleccionadas;
    }

    // 1. Ordenar las tareas de menor a mayor según su tiempo de finalización
    sort(tareas.begin(), tareas.end(), compararPorFin);

    // 2. Seleccionar siempre la primera tarea (la que termina más temprano)
    seleccionadas.push_back(tareas[0]);
    int ultimoFin = tareas[0].fin;

    // 3. Iterar sobre el resto de las tareas
    for (size_t i = 1; i < tareas.size(); ++i) {
        // Si la tarea actual inicia después o justo cuando terminó la última seleccionada
        if (tareas[i].inicio >= ultimoFin) {
            seleccionadas.push_back(tareas[i]);
            ultimoFin = tareas[i].fin; // Actualizamos el tiempo de finalización
        }
    }

    return seleccionadas;
}

int main() {
    // Ejemplo con las tareas: {id, inicio, fin}
    vector<Tarea> tareas = {
        {1, 1, 4},  // Tarea 1: [1, 4)
        {2, 3, 5},  // Tarea 2: [3, 5)
        {3, 0, 6},  // Tarea 3: [0, 6)
        {4, 5, 7},  // Tarea 4: [5, 7)
        {5, 8, 9}   // Tarea 5: [8, 9)
    };

    vector<Tarea> resultado = seleccionarTareasCompatibles(tareas);

    cout << "Maximo de tareas compatibles: " << resultado.size() << "\n";
    cout << "Tareas seleccionadas (ID: [inicio, fin)):\n";
    
    for (const auto& t : resultado) {
        cout << "- Tarea " << t.id << ": [" << t.inicio << ", " << t.fin << ")\n";
    }

    return 0;
}
