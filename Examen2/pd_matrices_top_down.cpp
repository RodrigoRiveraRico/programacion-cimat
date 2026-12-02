#include <iostream>
#include <vector>
#include <climits> // Para INT_MAX

// Enfoque top-down con memorización (recursividad)

using namespace std;

// Función recursiva para reconstruir la parentización óptima
void imprimirParentesis(int i, int j, const vector<vector<int>>& bracket, char& nombreMatriz) {
    if (i == j) {
        cout << nombreMatriz++;
        return;
    }

    cout << "(";
    imprimirParentesis(i, bracket[i][j], bracket, nombreMatriz);
    imprimirParentesis(bracket[i][j] + 1, j, bracket, nombreMatriz);
    cout << ")";
}

// Función recursiva principal (Top-Down)
int resolverRecursivo(int i, int j, const vector<int>& p, vector<vector<int>>& memo, vector<vector<int>>& bracket) {
    // Caso base: multiplicar una sola matriz cuesta 0 operaciones
    if (i == j) {
        return 0;
    }

    // Si este subproblema ya fue resuelto, devolver el valor guardado
    if (memo[i][j] != -1) {
        return memo[i][j];
    }

    int minCosto = INT_MAX;

    // Probar todos los posibles puntos de corte 'k'
    for (int k = i; k < j; k++) {
        int costo = resolverRecursivo(i, k, p, memo, bracket) +
                    resolverRecursivo(k + 1, j, p, memo, bracket) +
                    p[i - 1] * p[k] * p[j];

        if (costo < minCosto) {
            minCosto = costo;
            bracket[i][j] = k; // Guardar el corte óptimo para reconstruir la ruta
        }
    }

    // Guardar en la tabla de memorización y retornar
    return memo[i][j] = minCosto;
}

void matrixChainOrderTopDown(const vector<int>& p) {
    int n = p.size() - 1;

    // Inicializar tabla de memorización en -1 (indicando estados no calculados)
    vector<vector<int>> memo(n + 1, vector<int>(n + 1, -1));
    vector<vector<int>> bracket(n + 1, vector<int>(n + 1, 0));

    int minMultiplicaciones = resolverRecursivo(1, n, p, memo, bracket);

    cout << "Numero minimo de multiplicaciones escalares: " << minMultiplicaciones << endl;
    
    char nombreMatriz = 'A';
    cout << "Parentizacion optima: ";
    imprimirParentesis(1, n, bracket, nombreMatriz);
    cout << endl;
}

int main() {
    // Mismo ejemplo: A(40x20), B(20x30), C(30x10), D(10x30)
    vector<int> dimensiones = {40, 20, 30, 10, 30};

    matrixChainOrderTopDown(dimensiones);

    return 0;
}