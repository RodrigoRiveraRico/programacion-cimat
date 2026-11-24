#include <iostream>
#include <cstdlib> // Para abs()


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
        int izq_cont;   /**< La cantidad exacta de nodos que existen en su subárbol izquierdo */

        // Constructor
        Nodo(Item val) : dat(val), izq(nullptr), der(nullptr), izq_cont(0) {}
};

class BST {
private:
    Nodo* raiz; /**< Miembro : Apuntador a la raíz */
    int N;      /**< Miembro: Total de nodos */

    // Función recursiva para insertar un nuevo nodo.
    // No se permiten datos repetidos en el árbol.
    void insertarRecursivo(Nodo*& root, Item val) {
        // Recursivamente buscamos el lugar correcto para poner el nuevo nodo.
        // Caso base : insertar nodo
        if(root == nullptr){
            root = new Nodo(val);
            N++;
            return;
        }
        // Insertar a la izquierda
        else if(val <= root->dat){
            insertarRecursivo(root->izq, val);
            root->izq_cont++;
        }
        // Insertar a la derecha
        else if(val > root->dat){
            insertarRecursivo(root->der, val);
        }
    }
 
    // Función recursiva para determinar si el nodo root está balanceado o no.
    int isBalancedRecursivo(Nodo* root){

        // Si no se apunta a un nodo, la altura es cero.
        if(root==nullptr){
            return 0;
        }

        int depth_izq = isBalancedRecursivo(root->izq);
        int depth_der = isBalancedRecursivo(root->der);

        // Buscamos propagar -1 si el árbol está desbalanceado
        if(depth_izq == -1 || depth_der == -1 || abs(depth_izq - depth_der) > 1){
            return -1;
        }
        // Calculamos la altura del nodo root
        else{
            return 1 + max(depth_izq, depth_der);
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
    
    // Función que obtiene el k-ésimo elemento más pequeño, indexado desde 1
    Item buscarKesimoRecursivo(const Nodo* root, int k){

        // Rango (indexado desde 1)
        int c = root->izq_cont + 1;

        // Valor del k-ésimo elemento más pequeño
        Item valor;

        if(k == c){
            valor = root->dat;
        }

        if(k <= root->izq_cont){
            valor = buscarKesimoRecursivo(root->izq, k);
        }

        if(k > c){
            valor = buscarKesimoRecursivo(root->der, k-c);
        }

        return valor;
    }

    // Función que busca un nodo en el árbol para eliminarlo
    int buscarYEliminarRecursivo(Nodo*& root, Item valor){

        // Buscamos propagar 0 (cero) si no se eliminó ningún nodo
        // Buscamos propagar 1 (uno) si se eliminó el nodo

        if(root == nullptr){
            return 0;
        }

        if(valor == root->dat){
            eliminarNodo(root);
            N--;
            return 1;
        }
        else if(valor < root->dat){
            int eliminado = buscarYEliminarRecursivo(root->izq, valor);
            root->izq_cont -= eliminado;
            return eliminado;
        }
        else{
            return buscarYEliminarRecursivo(root->der, valor);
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
        nodo->izq_cont--;
        return valor_minimo;
    }

public:
    // Constructor del Árbol BST
    BST() : raiz(nullptr), N(0) {}

    // Destructor del Árbol BST
    ~BST() { liberarArbol(raiz); }

    // El usuario solo necesita poner el valor del nuevo nodo
    void insertar(Item val){
        insertarRecursivo(raiz, val);
    }

    bool isBalanceado() { 
        if(isBalancedRecursivo(raiz) >= 0){
            std::cout << "True";
            return true;
        }
        else{
            std::cout << "False";
            return false;
        }
    }
   
    // Imprimir Árbol en preorder
    void imprimirPreorder() {
        imprimirPreorderRecursivo(raiz);
    }

    // Función que imprime el k-ésimo elemento más pequeño (indexado desde 1)
    void buscarKesimo(int k){
        if(k > N || k <= 0){
            std::cout << "Fuera de rango\n";
        }
        else{
            std::cout << buscarKesimoRecursivo(raiz, k) << std::endl;
        }
    }

    // Función que elimina un nodo en caso de que exista
    void eliminar(Item valor){
        buscarYEliminarRecursivo(raiz, valor);
    }

};

int main(){

    BST mi_arbol = BST();

    // Cantidad de operaciones sobre el árbol
    int q;
    std::cin >> q;

    char accion;
    Item dato;
    int k;

    for(int i=0; i<q; i++){

        std::cin >> accion;

        if(accion=='I'){
            std::cin >> dato;
            mi_arbol.insertar(dato);
        }
        else if(accion=='B'){
            std::cin >> dato;
            mi_arbol.eliminar(dato);
        }
        else if(accion=='K'){
            std::cin >> k;
            mi_arbol.buscarKesimo(k);
        }
        
    }
}

/*
    mi_arbol.insertar(8);
    mi_arbol.insertar(4);
    mi_arbol.insertar(12);
    mi_arbol.insertar(2);
    mi_arbol.insertar(6);
    mi_arbol.insertar(10);
    mi_arbol.insertar(14);
    mi_arbol.insertar(1);
    mi_arbol.insertar(3);
    mi_arbol.insertar(5);
    mi_arbol.insertar(7);
    mi_arbol.insertar(9);
    mi_arbol.insertar(11);
    mi_arbol.insertar(13);
    mi_arbol.insertar(15);

*/