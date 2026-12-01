#include <iostream>
#include <vector>

////////////////////////////////////////////////////////////////////////////////
///////////////////// FUNCIONES AUXILIARES /////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
/**
 * @brief Función auxiliar para intercambiar elementos
 *
 * @param a Referencia a un elemento del arreglo
 * @param b Referencia a un elemento del arreglo
 */
void swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

void mostrarVector(const std::vector<int>& v){
    size_t num_elementos = v.size();
    // std::cout << "[";
    for(size_t i=0; i<num_elementos; i++)
        std::cout << v[i] << " ";
    // std::cout << "]";
    std::cout << "\n";
}

////////////////////////////////////////////////////////////////////////////////
/////////////////////////////// SHELL SORT /////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void shellsort(std::vector<int>& v) {

    size_t N = v.size();

    // Iteración sobre cada salto
    for(size_t gap = N/2; gap > 0; gap /= 2){

        // Iteración sobre cada elemento consecutivo a partir del índice gap
        for(size_t i = gap; i < N; i++){

            // Valor del elemento actual
            int key = v[i];

            // Índice del elemento gap-unidades anterior
            int j = i - gap; // Usamos int para poder asignar valores negativos

            // Seletion sort considerando el gap hacia atrás
            while(j>=0 && v[j]>key){

                v[j+gap] = v[j];

                j = j - gap;
            }

            v[j+gap] = key;

        }

        // if(gap==N/2){
        //     // Mostrar vector después de hacer sort cuando gap == N/2
        //     mostrarVector(v);
        // }

    }
}

////////////////////////////////////////////////////////////////////////////////
/////////////////////////////// QUICK SORT /////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
/**
 * @brief Función de partición para quick sort.
 *
 * Toma como pivote al último elemento del arreglo y ordena.
 * @param arr vector<int> El arreglo
 * @param ini int Índice inicio del arreglo
 * @param end int Índice final del arreglo
 * @return int Índice del pivote después de ordenar
 */
int partition(std::vector<int> &arr, int ini, int end)
{

    // Pivote : Último elemento del arreglo
    int pivote = arr[end];

    // Índice auxiliar para intercambios
    int i = ini - 1;
    // Índice que recorre el arreglo
    int j = ini;

    // Algoritmo de ordenamiento en función del pivote
    while (j < end)
    {
        // Mandamos a la izquierda todo aquello que sea menor al pivote
        if (arr[j] < pivote)
        {
            swap(arr[j], arr[++i]);
        }

        j++;
    }

    // Colocar el pivote en su correcta posición
    swap(arr[j], arr[++i]);

    // Índice del pivote después de ordenar
    return i;
}

/**
 * @brief Función quick sort
 * 
 * Time Complexity	  
 * Best	              O(n*log n)
 * Worst	          O(n2)
 * Average	          O(n*log n)
 * Space Complexity	  O(log n)
 * Stability	      No
 *
 * La función ordena tomando como pivote el último elemento del sub-arreglo (ver función partition)
 * @param arr vector<int> Sub-arreglo
 * @param ini int Índice inicio del sub-arreglo
 * @param end int Índice final del sub-arreglo
 */
void quickSort(std::vector<int> &arr, int ini, int end)
{

    // Caso base.
    // Si los índices se cruzan es porque no hay elementos que ordenar.
    // Si los índice son iguales, solo hay un elemento.
    if (end - ini <= 0)
    {
        return;
    }

    // Índice del pivote
    int pivote_idx = partition(arr, ini, end);

    // Sub-arreglo izquierdo
    quickSort(arr, ini, pivote_idx - 1);
    // Sub-arreglo derecho
    quickSort(arr, pivote_idx + 1, end);
}

////////////////////////////////////////////////////////////////////////////////
/////////////////////////////// HEAP SORT //////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
/**
 * @brief Función que transforma un arreglo en heap max
 *
 * @param arr vector<int> El arreglo
 * @param n int Tamaño del arreglo
 * @param i int Índice raíz
 */
void heapify(std::vector<int> &arr, int n, int i)
{
    // Siendo i el índice de la raíz, nos interesa comparar el valor de la raíz con sus hijos izquierdo y derecho
    int mayor_idx = i;
    int left_idx = i * 2 + 1;
    int right_idx = i * 2 + 2;

    // Importante verificar que los índices de los hijos están dentro del arreglo
    // Comprobamos si hijo a la izquierda es mayor que la raíz
    if (left_idx < n && arr[left_idx] > arr[mayor_idx])
    {
        mayor_idx = left_idx;
    }

    // Comprobamos si hijo a la derecha era en realidad el mayor.
    if (right_idx < n && arr[right_idx] > arr[mayor_idx])
    {
        mayor_idx = right_idx;
    }

    // Ya tenemos identificado el mayor : verificamos que haya que hacer un intercambio
    if (i != mayor_idx)
    {
        swap(arr[i], arr[mayor_idx]);

        // Recursividad : heapify al sub-árbol hijo del intercambio
        heapify(arr, n, mayor_idx);
    }
}

/**
 * @brief Función heap sort para ordenar un arreglo
 * 
 * Time Complexity	 
 * Best	              O(nlog n)
 * Worst	          O(nlog n)
 * Average	          O(nlog n)
 * Space Complexity	  O(1)
 * Stability     	  No
 *
 * @param arr vector<int> El arreglo
 * @param n int Tamaño del arreglo
 */
void heapSort(std::vector<int> &arr, int n)
{

    // Convertimos el arreglo en un heap max
    // A los nodo hoja no se le aplica heapify : empezamos desde el índice n/2 - 1
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }

    // Ya tenemos en la raíz del árbol al mayor de todos los elementos : intercambiamos con el último elemento del sub-arreglo
    for (int i = n - 1; i > 0; i--)
    {

        swap(arr[0], arr[i]);

        // Recursividad : heapify desde la ráiz del árbol
        heapify(arr, i, 0);
    }
}

////////////////////////////////////////////////////////////////////////////////
/////////////////////////////// MERGE SORT /////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void merge(std::vector<int>& v, size_t left, size_t mid, size_t right){

    // Número de elementos mitad izquierda
    size_t n1 = mid - left + 1;
    // Número de elementos mitad derecha
    size_t n2 = right - mid;

    // Vectores temporales. L : mitad izquierda. R : mitad derecha.
    std::vector<int> L(n1), R(n2);

    // Copiamos data en los vectores temporales
    for(size_t i=0; i<n1; i++){
        L[i] = v[left + i];
    }
    for(size_t j=0; j<n2; j++){
        R[j] = v[mid + 1 + j];
    }
    
    // Índices para movernos en los vectores
    size_t i=0;
    size_t j=0;
    size_t k=left;

    // Hacemos merge ordenando el vector original
    while(i<n1 && j <n2){
        if(L[i]<=R[j]){
            v[k] = L[i];
            i++;
        }
        else{
            v[k] = R[j];
            j++;
        }
        k++;
    }

    // Colocamos los elementos restantes de L[]
    while(i<n1){
        v[k] = L[i];
        i++;
        k++;
    }

    // Colocamos los elementos restante de R[]
    while(j<n2){
        v[k] = R[j];
        j++;
        k++;
    }
}

/**
 * @brief Función merge sort para ordenar un arreglo
 * 
 * Time Complexity
 * Best	                O(n*log n)
 * Worst	            O(n*log n)
 * Average	            O(n*log n)
 * Space Complexity	    O(n)
 * Stability	        Yes
 */
void mergeSort(std::vector<int> &arr, size_t ini, size_t end){
    
    if(ini < end){

        // También se puede hacer mid = (ini + end) / 2 pero no se prefiere esta opción que puede generar overflow en la suma
        size_t mid = ini + (end - ini) / 2;
    
        mergeSort(arr, ini, mid);
        mergeSort(arr, mid+1, end);
        merge(arr, ini, mid, end);
    }

}

int main(){

    // Número de elementos
    size_t N;
    std::cin >> N;

    // Declaración del vector
    std::vector<int> arreglo(N);

    // Llenado del vector
    for(size_t i=0;i<N;i++){
        std::cin >> arreglo[i];
    }

    // Ordenamiento //

    mostrarVector(arreglo);

    return 0;
}

/*

// Shell sort
shellsort(arreglo);

// Quick sort
quickSort(arreglo, 0, N - 1);

// Heap sort
heapSort(arreglo, N);

// Merge sort
mergeSort(arreglo, 0, N-1);

5
1 4 2 5 3

*/