#include <iostream>
#include <vector>
#include <algorithm>

/*
Un estudiante en Guanajuato tiene 4 días libres antes de sus exámenes 
y quiere repartirlos entre 3 materias (solo puede dedicar días enteros a cada materia). 
La tabla muestra los puntos ganados según los días asignados (x_i):
*/

/*
f*_k(x_k) = min_{u_k} { c_{x_k u_k} + f*_{k+1}(x_{k+1}) }

x_k         : Estado actual en la etapa k
x_{k+1}     : Estado al que se llega en la etapa k+1 dependiente del estado inicial x_k  y de la decisión u_k
f_k(x_k)    : Valor acumulado de la función objetivo para el estado x_k desde la etapa k hasta la N
c_{x_k u_k} : Valor inmediato de tomar la decisión u_k desde el estado x_k

*/

using namespace std;

int main() {
    int dias_totales = 4;
    int num_materias = 3;

    // Matriz de beneficios: puntos[materia][dias_asignados]
    vector<vector<int>> puntos = {
        {0, 3, 5, 7, 8}, // Materia 1 (índice 0)
        {0, 2, 6, 7, 8}, // Materia 2 (índice 1)
        {0, 4, 6, 7, 9}  // Materia 3 (índice 2)
    };

    // dp[t][s]: máximo puntaje desde la materia t hasta la última con s días disponibles
    vector<vector<int>> dp(num_materias + 1, vector<int>(dias_totales + 1, 0));
    
    // decision[t][s]: guarda los días óptimos (x_t) asignados en el estado (t, s)
    vector<vector<int>> decision(num_materias, vector<int>(dias_totales + 1, 0));

    // Llenado hacia atrás (de la última materia a la primera)
    for (int t = num_materias - 1; t >= 0; --t) {
        for (int s = 0; s <= dias_totales; ++s) {
            int mejor_puntaje = -1;
            int mejor_x = 0;

            for (int x = 0; x <= s; ++x) {
                int puntaje_actual = puntos[t][x] + dp[t + 1][s - x];
                if (puntaje_actual > mejor_puntaje) {
                    mejor_puntaje = puntaje_actual;
                    mejor_x = x;
                }
            }

            dp[t][s] = mejor_puntaje;
            decision[t][s] = mejor_x;
        }
    }

    // Mostrar resultado óptimo
    cout << "Puntaje maximo total: " << dp[0][dias_totales] << " puntos\n\n";

    // Reconstrucción de las decisiones óptimas
    cout << "Asignacion optima de dias:\n";
    int dias_restantes = dias_totales;
    for (int t = 0; t < num_materias; ++t) {
        int dias_asignados = decision[t][dias_restantes];
        cout << "- Materia " << (t + 1) << ": " << dias_asignados << " dia(s)\n";
        dias_restantes -= dias_asignados;
    }

    return 0;
}
