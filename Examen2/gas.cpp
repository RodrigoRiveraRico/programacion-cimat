#include <iostream>
#include <climits>      // Para INT_MAX

int main(){

    // Litros máximos del vehículo
    int C;
    std::cin >> C;

    // km/L Rendimiento
    int kpl;
    std::cin >> kpl;

    // Cantidad de gasolineras
    int n;
    std::cin >> n;

    // Arreglo de distancias
    int distanicas[n];
    for(int i=0; i<n; i++){
        int d;
        std::cin >> d;
        distanicas[i] = d;
    }

    // Arreglo de costos
    float costos[n];
    for(int i=0; i<n; i++){
        float c;
        std::cin >> c;
        costos[i] = c;
    }
    
    // dp[i] : mínimo costo acumulado para llegar a la estación i y llenar el tanque en ella (0 <= i < n)
    float dp[n];

    // Caso base (i=0) 
    // Llenado del tanque
    dp[0] = C * costos[0];

    // Transición (i>0)
    // Para cada una de las gasolineras
    for(int i=1; i<n; i++){
        
        // Aquí guardamos el gasto mínimo en cada estación i-ésima
        float gasto_minimo = INT_MAX;

        // Consideramos los óptimos de las gasolineras anteriores
        for(int j=0; j<i; j++){

            // Consideramos las gasolineras que están dentro de la autonomía máxima del vehículo
            // Se garantiza que para cada par de gasolineras consecutivas la condición se cumple
            if( (distanicas[i]-distanicas[j]) <= C *kpl ){

                // Cálculo del gasto por haber llenado en la gasolinera j-ésima
                float gasto_actual = dp[j] + (distanicas[i] - distanicas[j]) * costos[i] / kpl;

                // Guardamos el gasto mínimo
                if(gasto_actual < gasto_minimo){
                    gasto_minimo = gasto_actual;
                }
            }
        }

        // dp[i] = min ( dp[j] + (d_i - d_j) * c_i / kpl )
        dp[i] = gasto_minimo;
    }

    // Mostrar resultado óptimo (parte entera)
    std::cout << static_cast<int>(dp[n-1]);

    return 0;
}