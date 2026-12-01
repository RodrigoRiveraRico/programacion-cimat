#include <iostream>

// Definición para el tipo de dato de los nodos
typedef int Item;

// Función auxiliar para calcular el máximo (alturas)
int max(int A, int B){
    return A > B ? A : B;
}

/** Clase nodo 
  * Diremos que la altura del nodo es la cantidad máxima de nodos que hay a la izquierda o derecha, y que están en un mismo camino.
  * Cada nodo hoja tiene altura 1.
  */
class Nodo{
    public:
        // Miembros
        Item dat;       /**< Dato */
        Nodo* izq;      /**< Nodo a la izquierda */
        Nodo* der;      /**< Nodo a la derecha */
        int altura;     /**< Altura del nodo */
        int tam;        /**< Tamaño del sub-árbol que encabeza */

        // Constructor
        Nodo(Item val) : dat(val), izq(nullptr), der(nullptr), altura(1), tam(1) {}
};

class ArbolAVL {
private:
    Nodo* raiz; /**< Miembro : Apuntador a la raíz */

    // Función para obtener la altura de un nodo
    // Nota: Usamos Nodo* pues no modificamos el apuntador recibido.
    // Árbol vacío : altura 0
    // Hoja : altura 1
    int getAltura(Nodo* nodo){
        // Si no se está apuntando a ningún nodo
        if(nodo==nullptr){
            return 0;
        }

        return nodo->altura;
    }
    
    // Función auxiliar para obtener el tamaño del sub-árbol que encabeza nodo
    int getTam(Nodo* nodo){

        // Si no está apuntando a ningunún nodo
        if(nodo==nullptr){
            return 0;
        }

        return nodo->tam;
    }    

    // Función para calcular el factor de balance
    // Nota: Usamos Nodo* pues no modificamos el apuntador recibido.
    // FB(n) = h(n_izq) - h(n_der)
    // -1 <= FB(n) <= 1
    int getFactorBalance(Nodo* root) {
        // Si no se está apuntando a ningún nodo
        if(root==nullptr){
            return 0;
        }

        return getAltura(root->izq) - getAltura(root->der);
    }
    
    // Función auxiliar para actualizar la altura de un nodo root.
    void actualizarAltura(Nodo* root){
        if(root == nullptr){
            return;
        }

        root->altura = 1 + max(
            getAltura(root->izq),
            getAltura(root->der)
        );
    }

    // Función auxiliar para actualizar el tamaño del sub-árbol que encabeza root
    void actualizarTam(Nodo* root){
        if(root==nullptr){
            return;
        }

        root->tam = 1 + getTam(root->izq) + getTam(root->der);
    }
    
    // Función que actualiza altura y tamaño de root
    void update(Nodo* root){
        actualizarAltura(root);
        actualizarTam(root);
    }

    // Función para rotación derecha sobre nodo root
    void rotacion_derecha(Nodo*& root) {
        Nodo* y = root;
        Nodo* x = root->izq;

        y->izq = x->der;
        x->der = y;

        root = x;

        update(y);
        update(x);
    }

    // Función para rotación izquierda sobre nodo root
    void rotacion_izquierda(Nodo*& root) {
        Nodo* x = root;
        Nodo* y = root->der;

        x->der = y->izq;
        y->izq = x;

        root = y;

        update(x);
        update(y);
    }

    // Función auxiliar para rebalancear
    void rebalancear(Nodo*& root){

        if(root == nullptr){
            return;
        }

        update(root);

        int balance = getFactorBalance(root);

        // Caso LL
        if(balance > 1 && getFactorBalance(root->izq) >= 0){
            rotacion_derecha(root);
        }
        // Caso RR
        else if(balance < -1 && getFactorBalance(root->der) <= 0){
            rotacion_izquierda(root);
        }
        // Caso LR
        else if(balance > 1 && getFactorBalance(root->izq) < 0){
            rotacion_izquierda(root->izq);
            rotacion_derecha(root);
        }
        // Caso RL
        else if(balance < -1 && getFactorBalance(root->der) > 0){
            rotacion_derecha(root->der);
            rotacion_izquierda(root);
        }
    }

    // Función recursiva para insertar un nuevo nodo.
    // No se permiten datos repetidos en el árbol.
    void insertarRecursivo(Nodo*& root, Item val) {
        // Recursivamente buscamos el lugar correcto para poner el nuevo nodo.
        // Caso base : insertar nodo
        if(root == nullptr){
            root = new Nodo(val);
            return;
        }
        // Insertar a la izquierda
        else if(val < root->dat){
            insertarRecursivo(root->izq, val);
        }
        // Insertar a la derecha
        else if(val > root->dat){
            insertarRecursivo(root->der, val);
        }
        // Ignorar el nodo. Ya existe el dato en el árbol.
        else{
            return;
        }

        // Notar que esto aplica a cada nodo en la recursión
        rebalancear(root);

    }

    // Función recursiva para eliminar un nodo
    bool eliminarRecursivo(Nodo*& root, Item val){
        
        // false : no existe nodo a eliminar
        // true : se eliminó el nodo
        bool eliminacion;

        // Caso base
        if(root == nullptr){
            return false;
        }

        if(val == root->dat){
            eliminarNodo(root);

            if(root != nullptr){
                rebalancear(root);
            }

            return true;
        }
        else if(val < root->dat){
            eliminacion = eliminarRecursivo(root->izq, val);
        }
        else{
            eliminacion = eliminarRecursivo(root->der, val);
        }

        if(eliminacion == false){
            return false;
        }
        else{
            rebalancear(root);
            return true;
        }

    }

    // Función para eliminar un nodo
    void eliminarNodo(Nodo*& nodo){

        // Si tiene un hijo o es nodo hoja
        if(nodo->izq == nullptr){
            Nodo* temp = nodo;
            nodo = nodo->der;
            delete temp;
        }

        else if(nodo->der == nullptr){
            Nodo* temp = nodo;
            nodo = nodo->izq;
            delete temp;
        }

        // Entonces tiene dos hijos
        else{
            nodo->dat = eliminarMinimoRecursivo(nodo->der);
        }
    }

    // Función que elimina el nodo mínimo de un sub-árbol
    Item eliminarMinimoRecursivo(Nodo*& nodo){

        if(nodo->izq == nullptr){

            Nodo* temp = nodo;
            Item valor = nodo->dat;

            nodo = nodo->der;
            delete temp;

            return valor;
        }

        Item valor_minimo = eliminarMinimoRecursivo(nodo->izq);
        
        rebalancear(nodo);

        return valor_minimo;
    }    

    // Función recursiva que obtiene el k-ésimo menor
    // Si return es true  : valor es el k-ésimo menor
    // Si return es false : valor no contiene al k-ésimo menor
    bool seleccionarRecursivo(Nodo* root, int k, Item& valor){

        if(root == nullptr || k < 1 || k > root->tam){
            return false;
        }

        int tam_izq = getTam(root->izq);

        if(k == tam_izq + 1){
            valor = root->dat;
            return true;
        }

        if(k <= tam_izq){
            return seleccionarRecursivo(root->izq, k, valor);
        }

        return seleccionarRecursivo(
            root->der,
            k - tam_izq - 1,
            valor
        );
    }

    // Función recursiva para imprimir en preorder
    // Nota: Usamos Nodo* pues no modificamos el apuntador recibido.
    void imprimirPreorderRecursivo(Nodo* root) {
        
        if(root == nullptr){
            return;
        }

        std::cout << root->dat << " ";

        imprimirPreorderRecursivo(root->izq);
        imprimirPreorderRecursivo(root->der);
    }
    void imprimirInorderRecursivo(Nodo* root){

        if(root == nullptr){
            return;
        }

        imprimirInorderRecursivo(root->izq);

        std::cout << root->dat << " ";

        imprimirInorderRecursivo(root->der);
    }
    
    // Función recursiva para liberar todo el árbol
    void liberarArbol(Nodo*& root){
        // Si no se está apuntando a ningún nodo
        if(root==nullptr){
            return;
        }

        // Recurividad hacia el hijo izquierdo
        liberarArbol(root->izq);
        // Recursividad hacia el hijo derecho
        liberarArbol(root->der);
        // Liberar
        delete root;
        // Aterrizar
        root = nullptr;
    }
    
public:
    // Constructor del Árbol AVL
    ArbolAVL() : raiz(nullptr) {}

    // Destructor del Árbol AVL
    ~ArbolAVL() { liberarArbol(raiz); }

    // El usuario solo necesita poner el valor del nuevo nodo
    // O(log n)
    void insertar(Item val){
        insertarRecursivo(raiz, val);
    }
    // O(log n)
    bool eliminar(Item val){
        return eliminarRecursivo(raiz, val);
    }
    // O(log n)
    bool buscar(Item val){
        // Algoritmo iterativo

        Nodo* actual = raiz;

        while(actual != nullptr){

            if(val == actual->dat){
                return true;
            }
            else if(val < actual->dat){
                actual = actual->izq;
            }
            else{
                actual = actual->der;
            }
        }

        return false;
    }

    // O(n)
    void imprimirPreorder() {
        imprimirPreorderRecursivo(raiz);
        std::cout << "\n";
    }
    // O(n)
    void imprimirInorder(){
        imprimirInorderRecursivo(raiz);
        std::cout << "\n";
    }

    // O(1)
    int size(){
        return getTam(raiz);
    }
    // O(1)
    int altura(){
        return getAltura(raiz);
    }

    // O(log n)
    bool minimo(Item& valor){

        if(raiz == nullptr){
            return false;
        }

        Nodo* actual = raiz;

        while(actual->izq != nullptr){
            actual = actual->izq;
        }

        valor = actual->dat;

        return true;
    }
    // O(log n)
    bool maximo(Item& valor){

        if(raiz == nullptr){
            return false;
        }

        Nodo* actual = raiz;

        while(actual->der != nullptr){
            actual = actual->der;
        }

        valor = actual->dat;

        return true;
    }

    // O(log n)
    bool seleccionar(int k, Item& valor){
        return seleccionarRecursivo(raiz, k, valor);
    }

    // O(log n)
    int rango(Item val){

        Nodo* actual = raiz;

        int resultado = 0;

        while(actual != nullptr){

            if(val <= actual->dat){
                actual = actual->izq;
            }
            else{
                resultado += 1 + getTam(actual->izq);
                actual = actual->der;
            }
        }

        return resultado;
    }
};

int main(){

    // Cantidad de elementos a insertar
    size_t n;
    std::cin >> n;

    // Inicializar árbol
    ArbolAVL mi_arbol;

    return 0;
}

/*

Te dejo una lista de operaciones que considero interesantes para completar tu árbol.
Operación	Complejidad	Prioridad
Insertar	\(O(\log n)\)	Necesaria
Eliminar	\(O(\log n)\)	Necesaria
Buscar	\(O(\log n)\)	Necesaria
Obtener altura	\(O(1)\)	Recomendada
Obtener tamaño	\(O(1)\)	Recomendada
Mínimo / máximo	\(O(\log n)\)	Recomendada
Inorder	\(O(n)\)	Recomendada
Preorder	\(O(n)\)	Implementada
Postorder	\(O(n)\)	Opcional
Recorrido por niveles	\(O(n)\)	Opcional
Seleccionar k-ésimo	\(O(\log n)\)	Muy interesante
Obtener rango	\(O(\log n)\)	Muy interesante
Eliminar mínimo / máximo	\(O(\log n)\)	Recomendada
Vaciar árbol	\(O(n)\)	Implementada internamente

*/