#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Estructura para representar una arista dirigida con peso
struct Arista {
    int destino;
    int peso;
};

const int INF = 1e9;

int main() {
    // Mapeo de nodos: A=0, B=1, C=2, D=3, E=4, F=5, G=6, H=7, I=8, J=9
    int n = 10;
    vector<char> nombres = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J'};
    
    // Lista de adyacencia del grafo de la diapositiva
    vector<vector<Arista>> grafo(n);
    
    // Etapa 1 -> Etapa 2
    grafo[0] = {{1, 2}, {2, 4}, {3, 2}}; // A -> B(2), C(4), D(2)
    
    // Etapa 2 -> Etapa 3
    grafo[1] = {{4, 7}, {5, 4}, {6, 6}}; // B -> E(7), F(4), G(6)
    grafo[2] = {{4, 3}, {5, 2}, {6, 4}}; // C -> E(3), F(2), G(4)
    grafo[3] = {{4, 4}, {5, 1}, {6, 5}}; // D -> E(4), F(1), G(5)
    
    // Etapa 3 -> Etapa 4
    grafo[4] = {{7, 1}, {8, 4}};         // E -> H(1), I(4)
    grafo[5] = {{7, 6}, {8, 3}};         // F -> H(6), I(3)
    grafo[6] = {{7, 3}, {8, 3}};         // G -> H(3), I(3)
    
    // Etapa 4 -> Destino
    grafo[7] = {{9, 3}};                 // H -> J(3)
    grafo[8] = {{9, 4}};                 // I -> J(4)

    // Arreglo dp[u]: costo mínimo desde el nodo 'u' hasta el destino 'J' (nodo 9)
    vector<int> dp(n, INF);
    // Arreglo siguiente[u]: guarda el nodo óptimo al que se debe avanzar desde 'u'
    vector<int> siguiente(n, -1);

    // Caso base: el costo de llegar desde J hasta J es 0
    dp[9] = 0;

    // Programación dinámica hacia atrás (de J hacia A)
    // Como el grafo ya está ordenado topológicamente (0 a 9), iteramos en reversa
    for (int u = n - 2; u >= 0; --u) {
        // auto deduce el tipo de una variable
        // const auto& para evitar copias y conservar la inmutabilidad.
        // Recorrer todo el contenedor grafo[u]
        for (const auto& arista : grafo[u]) {
            int v = arista.destino;
            int costo = arista.peso + dp[v];
            
            if (costo < dp[u]) {
                dp[u] = costo;
                siguiente[u] = v;
            }
        }
    }

    // Imprimir resultados
    cout << "Costo minimo desde A hasta J: " << dp[0] << "\n";
    cout << "Una ruta optima: ";
    
    int actual = 0;
    while (actual != -1) {
        cout << nombres[actual];
        if (siguiente[actual] != -1) cout << " -> ";
        actual = siguiente[actual];
    }
    cout << "\n";

    return 0;
}
