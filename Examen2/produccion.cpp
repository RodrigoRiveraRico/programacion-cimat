#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void ensamblajeOptimo(const vector<vector<int>>& a, 
                      const vector<vector<int>>& t, 
                      const vector<int>& e, 
                      const vector<int>& x) {
    int n = a[0].size(); // Número de estaciones por línea

    // Tablas de Programación Dinámica para tiempos mínimos
    vector<int> f1(n), f2(n);
    
    // Tablas para reconstruir el camino (guardan de qué línea venimos: 1 o 2)
    vector<int> l1(n), l2(n);

    // 1. Casos base: entrada a la primera estación (índice 0)
    f1[0] = e[0] + a[0][0];
    f2[0] = e[1] + a[1][0];

    // 2. Llenado de tablas (desde la estación 2 hasta n, índices 1 a n-1)
    for (int j = 1; j < n; ++j) {
        // Evaluar opciones para llegar a la estación j de la Línea 1
        int seguir_L1 = f1[j - 1] + a[0][j];
        int cambiar_a_L1 = f2[j - 1] + t[1][j - 1] + a[0][j];

        if (seguir_L1 <= cambiar_a_L1) {
            f1[j] = seguir_L1;
            l1[j] = 1;
        } else {
            f1[j] = cambiar_a_L1;
            l1[j] = 2;
        }

        // Evaluar opciones para llegar a la estación j de la Línea 2
        int seguir_L2 = f2[j - 1] + a[1][j];
        int cambiar_a_L2 = f1[j - 1] + t[0][j - 1] + a[1][j];

        if (seguir_L2 <= cambiar_a_L2) {
            f2[j] = seguir_L2;
            l2[j] = 2;
        } else {
            f2[j] = cambiar_a_L2;
            l2[j] = 1;
        }
    }

    // 3. Evaluar tiempos de salida para encontrar el óptimo global
    int tiempo_minimo;
    int linea_final;

    if (f1[n - 1] + x[0] <= f2[n - 1] + x[1]) {
        tiempo_minimo = f1[n - 1] + x[0];
        linea_final = 1;
    } else {
        tiempo_minimo = f2[n - 1] + x[1];
        linea_final = 2;
    }

    // 4. Reconstruir la ruta hacia atrás
    vector<int> ruta(n);
    int linea_actual = linea_final;
    ruta[n - 1] = linea_actual;

    for (int j = n - 1; j >= 1; --j) {
        if (linea_actual == 1) {
            linea_actual = l1[j];
        } else {
            linea_actual = l2[j];
        }
        ruta[j - 1] = linea_actual;
    }

    // 5. Imprimir resultados
    cout << "Tiempo minimo total: " << tiempo_minimo << "\n\n";
    cout << "Ruta optima de estaciones:\n";
    for (int j = 0; j < n; ++j) {
        cout << "Estacion " << j + 1 << " -> Linea " << ruta[j] << "\n";
    }
}

int main() {
    // Ejemplo clásico (6 estaciones por línea)
    // Tiempos de ensamblado a[linea][estacion]
    vector<vector<int>> a = {
        {7, 9, 3, 4, 8, 4}, // Línea 1
        {8, 5, 6, 4, 5, 7}  // Línea 2
    };

    // Tiempos de transferencia t[linea_origen][estacion_origen]
    // Tiene tamaño n - 1
    vector<vector<int>> t = {
        {2, 3, 1, 3, 4}, // De Línea 1 a Línea 2
        {2, 1, 2, 2, 1}  // De Línea 2 a Línea 1
    };

    // Tiempos de entrada e[linea] y salida x[linea]
    vector<int> e = {2, 4};
    vector<int> x = {3, 2};

    ensamblajeOptimo(a, t, e, x);

    return 0;
}
