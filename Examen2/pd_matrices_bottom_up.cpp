#include <iostream>
#include <vector>
#include <climits>  // Para INT_MAX

// Enfoque bottom-up / tabulación

using namespace std;

// Función recursiva para imprimir la parentización óptima
void imprimirParentesis(int i, int j, const vector<vector<int>>& bracket, char& nombreMatriz) {
    // Si solo hay una matriz en el subproblema, imprimir su letra
    if (i == j) {
        cout << nombreMatriz++;
        return;
    }

    cout << "(";

    // Imprimir recursivamente desde i hasta el punto de corte óptimo k
    imprimirParentesis(i, bracket[i][j], bracket, nombreMatriz);

    // Imprimir recursivamente desde k + 1 hasta j
    imprimirParentesis(bracket[i][j] + 1, j, bracket, nombreMatriz);

    cout << ")";
}

// Función principal de Programación Dinámica
void matrixChainOrder(const vector<int>& p) {
    // El número de matrices es el tamaño del arreglo de dimensiones menos 1
    int n = p.size() - 1;

    // dp[i][j] almacenará el costo mínimo para multiplicar las matrices desde i hasta j
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

    // bracket[i][j] almacenará el índice 'k' óptimo donde se divide el producto
    vector<vector<int>> bracket(n + 1, vector<int>(n + 1, 0));

    // L es la longitud de la cadena de matrices que estamos considerando (de 2 a n)
    for (int L = 2; L <= n; L++) {
        for (int i = 1; i <= n - L + 1; i++) {
            int j = i + L - 1;
            dp[i][j] = INT_MAX;

            // Probar todos los posibles puntos de corte 'k' entre i y j
            for (int k = i; k <= j - 1; k++) {
                // Costo = costo izquierdo + costo derecho + costo de multiplicar ambos resultados
                int costo = dp[i][k] + dp[k + 1][j] + p[i - 1] * p[k] * p[j];

                if (costo < dp[i][j]) {
                    dp[i][j] = costo;
                    bracket[i][j] = k; // Guardar el punto de corte óptimo
                }
            }
        }
    }

    // Mostrar resultados
    cout << "Numero minimo de multiplicaciones escalares: " << dp[1][n] << endl;
    
    char nombreMatriz = 'A';
    cout << "Parentizacion optima: ";
    imprimirParentesis(1, n, bracket, nombreMatriz);
    cout << endl;
}

int main() {
    // Ejemplo: 4 matrices con las siguientes dimensiones:
    // A: 40x20, B: 20x30, C: 30x10, D: 10x30
    vector<int> dimensiones = {40, 20, 30, 10, 30};

    matrixChainOrder(dimensiones);

    return 0;
}