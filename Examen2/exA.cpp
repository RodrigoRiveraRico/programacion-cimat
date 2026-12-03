#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

/*
3 1 4  0 1 2 3 1.5 3.0 4.5 6.0
*/

int main(){

    // Litros
    int C;
    std::cin >> C;

    // km/L
    int kpl;
    std::cin >> kpl;

    // Gasolineras
    int n;
    std::cin >> n;

    // Vector distancias
    int distancias[n];
    for(int i=0; i<n; i++){
        int d;
        std::cin >> d;
        distancias[i] = d;
    }

    // Vector costos
    float costos[n];
    for(int i=0; i<n; i++){
        float c;
        std::cin >> c;
        costos[i] = c;
    }


    // dp[t][s] : mínimo costo desde la estación t hasta la última con s litros disponibles
    float dp[n+1][C+1];

    /*
    No logré meter la condición de la distancia entre gasolineras
    */

    // Llenado hacia atrás (de la última materia a la primera)
    for (int t = n - 1; t >= 0; --t) {
        for (int s = 0; s <= C; ++s) {
            float menor_gasto = INT_MAX;
            
            for (int x = 0; x <= s; ++x) {
                if(distancias[x+1]-distancias[x] > kpl*x){
                    continue;
                }
                float gasto_actual = costos[t]*x + dp[t + 1][s - x];
                if (gasto_actual < menor_gasto) {
                    menor_gasto = gasto_actual;
                }
            }

            // std::cout << menor_gasto << " ";
            dp[t][s] = menor_gasto;
        }
    }

    // Mostrar resultado óptimo
    std::cout << "Gasto mínimo total: " << dp[0][C] << " $\n\n";

    return 0;
}