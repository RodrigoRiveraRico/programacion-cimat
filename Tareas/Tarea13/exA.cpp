#include <iostream>

// Definición para el tipo de dato de los nodos
typedef int Item;

// Función auxiliar para calcular el máximo (alturas)
size_t max(size_t A, size_t B){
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
        size_t altura;  /**< Altura del nodo */
        size_t tam;     /**< Tamaño del sub-árbol que encabeza */

        // Constructor
        Nodo(Item val) : dat(val), izq(nullptr), der(nullptr), altura(1), tam(1) {}
};

class ArbolAVL {
private:
    Nodo* raiz; /**< Miembro : Apuntador a la raíz */

    // Función para obtener la altura de un nodo
    // Nota: Usamos Nodo* pues no modificamos el apuntador recibido.
    size_t getAltura(Nodo* nodo){
        // Si no se está apuntando a ningún nodo
        if(nodo==nullptr){
            return 0;
        }

        return nodo->altura;
    }
    
    // Función auxiliar para obtener el tamaño del sub-árbol que encabeza nodo
    size_t getTam(Nodo* nodo){

        // Si no está apuntando a ningunún nodo
        if(nodo==nullptr){
            return 0;
        }

        return nodo->tam;
    }    

    // Función para calcular el factor de balance
    // Nota: Usamos Nodo* pues no modificamos el apuntador recibido.
    int getFactorBalance(Nodo* root) {
        // Si no se está apuntando a ningún nodo
        if(root==nullptr){
            return 0;
        }

        // OJO size_t puede ser más grande que int. Posible pérdida de datos en la conversión.
        return static_cast<int>(getAltura(root->izq)) - static_cast<int>(getAltura(root->der));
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

        // Actualizamos el valor de la altura del nodo root (notar que esto aplica a cada nodo en la recursión)
        update(root);

        int balance = getFactorBalance(root);

        // Evaluar los 4 casos de rotación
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

    /**
     * @brief Función que inserta nuevos nodos de forma recursiva para un árbol AVL
     * 
     * Además, calcula la cantidad de inversiones en una permutación.
     * @param root Nodo* Referencia a un aputador de nodo
     * @param val Item Valor del nodo
     * @param contador size_t Referencia a una variable que contabiliza las inversiones en una permutación
     */
    void insertarRecursivoInversiones(Nodo*& root, Item val, size_t& contador) {
        // Recursivamente buscamos el lugar correcto para poner el nuevo nodo.
        // Caso base : insertar nodo
        if(root == nullptr){
            root = new Nodo(val);
            return;
        }
        // Insertar a la izquierda
        else if(val < root->dat){
            insertarRecursivoInversiones(root->izq, val, contador);
            // Número de inversiones = root + sub-árbol derecho
            contador += 1 + getTam(root->der);
        }
        // Insertar a la derecha
        else if(val > root->dat){
            insertarRecursivoInversiones(root->der, val, contador);
        }
        // Ignorar el nodo. Ya existe el dato en el árbol.
        else{
            return;
        }

        // Actualizamos el valor de la altura del nodo root (notar que esto aplica a cada nodo en la recursión)
        // actualizarAltura(root);
        update(root);

        // Evaluar los 4 casos de rotación
        // Caso LL
        if(getFactorBalance(root) > 1 && getFactorBalance(root->izq) >= 0){
            rotacion_derecha(root);
        }
        // Caso RR
        else if(getFactorBalance(root) < -1 && getFactorBalance(root->der) <= 0){
            rotacion_izquierda(root);
        }
        // Caso LR
        else if(getFactorBalance(root) > 1 && getFactorBalance(root->izq) < 0){
            rotacion_izquierda(root->izq);
            rotacion_derecha(root);
        }
        // Caso RL
        else if(getFactorBalance(root) < -1 && getFactorBalance(root->der) > 0){
            rotacion_derecha(root->der);
            rotacion_izquierda(root);
        }
    }

    // Función recursiva para imprimir en preorder
    // Nota: Usamos Nodo* pues no modificamos el apuntador recibido.
    void imprimirPreorderRecursivo(Nodo* root) {
        
        if(root == nullptr){
            return;
        }

        std::cout << root->dat << "\n";

        imprimirPreorderRecursivo(root->izq);
        imprimirPreorderRecursivo(root->der);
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
    ArbolAVL() { raiz = nullptr; }

    // Destructor del Árbol AVL
    ~ArbolAVL() { liberarArbol(raiz); }

    // El usuario solo necesita poner el valor del nuevo nodo
    void insertar(Item val){
        insertarRecursivo(raiz, val);
    }

    // Función para contar las inversiones en una permutación cada que se inserta un nuevo nodo.
    size_t contarInversiones(Item val){

        size_t contador = 0;
        insertarRecursivoInversiones(raiz, val, contador);
        return contador;
    }
   
    // Imprimir Árbol en preorder
    void imprimirPreorder() {
        imprimirPreorderRecursivo(raiz);
    }

};

int main(){

    // Cantidad de elementos a insertar
    size_t n;
    std::cin >> n;

    // Inicializar árbol
    ArbolAVL mi_arbol = ArbolAVL();

    size_t cantidad_inversiones = 0;
    // Inserciones
    for(size_t i=0;i<n;i++){
        Item input;
        std::cin >> input;
        cantidad_inversiones += mi_arbol.contarInversiones(input);
    }

    std::cout << cantidad_inversiones;

    return 0;
}

/*

*/