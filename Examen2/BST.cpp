#include <iostream>
#include <cstdlib> // Para abs()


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

        // Constructor
        Nodo(Item val) : dat(val), izq(nullptr), der(nullptr) {}
};

class BST {
private:
    Nodo* raiz; /**< Miembro : Apuntador a la raíz */

    //>>>> INSERCIÓN Y ELIMINACIÓN <<<<//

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
    }

    // Función recursiva para eliminar un nodo
    bool eliminarRecursivo(Nodo*& root, Item val){
        
        // false : no existe nodo a eliminar
        // true : se eliminó el nodo

        // Caso base
        if(root == nullptr){
            return false;
        }

        if(val == root->dat){
            eliminarNodo(root);
            return true;
        }
        else if(val < root->dat){
            return eliminarRecursivo(root->izq, val);
        }
        else{
            return eliminarRecursivo(root->der, val);
        }
    }

    // Función para eliminar un nodo
    void eliminarNodo(Nodo*& root){

        // Si tiene un hijo o es nodo hoja
        if(root->izq == nullptr){
            Nodo* temp = root;
            root = root->der;
            delete temp;
        }

        else if(root->der == nullptr){
            Nodo* temp = root;
            root = root->izq;
            delete temp;
        }

        // Entonces tiene dos hijos
        else{
            root->dat = eliminarMinimoRecursivo(root->der);
        }
    }

    // Función que elimina el nodo mínimo de un sub-árbol
    Item eliminarMinimoRecursivo(Nodo*& root){

        if(root->izq == nullptr){

            Nodo* temp = root;
            Item valor = root->dat;

            root = root->der;
            delete temp;

            return valor;
        }

        Item valor_minimo = eliminarMinimoRecursivo(root->izq);
        return valor_minimo;
    }

    //>>>> BÚSQUEDA <<<<//

    // Función recursiva para buscar un nodo
    bool buscarRecursivo(Nodo* root, Item val){
        
        // Caso base : Árbol vacío o no existe el nodo
        if(root == nullptr){
            return false;
        }

        if(val == root->dat){
            return true;
        }
        else if(val < root->dat){
            return buscarRecursivo(root->izq, val);
        }
        else{
            return buscarRecursivo(root->der, val);
        }
    }
    
    // Función recursiva para encontrar nodo precedesor a un nodo existente en el árbol
    Nodo* inorderPredecessor(Nodo* root, Nodo* pred, Item val, bool& encontrado){

        if(root == nullptr){
            return pred;
        }

        if(root->dat == val){
            encontrado = true;  // El nodo existe en el árbol
            if(root->izq != nullptr){
                return maximoRecursivo(root->izq);
            }
            return pred;
        }
        else if(val < root->dat){
            return inorderPredecessor(root->izq, pred, val, encontrado);
        }
        else{
            pred = root;
            return inorderPredecessor(root->der, pred, val, encontrado);
        }

    }
    
    // Función para encontrar nodo sucesor a un nodo  existente en el árbol
    Nodo* inorderSuccessor(Nodo* root, Nodo* succ, Item val, bool& encontrado){

        if(root == nullptr){
            return succ;
        }

        if(root->dat == val){
            encontrado = true;  // El nodo existe en el árbol
            if(root->der != nullptr){
                return minimoRecursivo(root->der);
            }
        }
        else if(val < root->dat){
            succ = root;
            return inorderSuccessor(root->izq, succ, val, encontrado);
        }
        else{
            return inorderSuccessor(root->der, succ, val, encontrado);
        }

        return succ;
    }

    // Funicón rescuriva para encontrar el k-ésimo menor inorder
    // root   : nodo
    // k      : k-ésimo elemento a buscar
    // kesimo : valor del k-ésimo nodo
    // cont   : contador
    void kesimoMenorRecursivo(Nodo* root, int k, Item& kesimo, int& cont){

        // Caso base o parada temprana si ya encontramos el valor
        if(root == nullptr || cont > k){
            return;
        }

        // Buscar en sub-árbol izq
        kesimoMenorRecursivo(root->izq, k, kesimo, cont);
        
        // Procesar root
        cont++;
        if(cont == k){
            kesimo = root->dat;
            return;
        }

        // Buscar en subárbol der
        kesimoMenorRecursivo(root->der, k, kesimo, cont);
    }

    //>>>> ANÁLISIS <<<<//

    // Función recursiva para determinar si el nodo root está balanceado o no.
    // Está balanceado si |depth_izq - depth_der| <= 1
    int isBalancedRecursivo(Nodo* root){

        // Si no se apunta a un nodo, la altura es cero.
        if(root==nullptr){
            return 0;
        }

        int depth_izq = isBalancedRecursivo(root->izq);
        int depth_der = isBalancedRecursivo(root->der);

        // Buscamos propagar -1 si el árbol está desbalanceado
        if(depth_izq == -1 || depth_der == -1 || std::abs(depth_izq - depth_der) > 1){
            return -1;
        }
        // Calculamos la altura del nodo root
        else{
            return 1 + max(depth_izq, depth_der);
        }
    }

    // Función recursiva para obtener la altura
    // Nodo hoja tiene altura 1
    // Árbol vacío tiene altura 0
    int alturaRecursiva(Nodo* root){

        if(root == nullptr){
            return 0;
        }

        int altura_izq = alturaRecursiva(root->izq);
        int altura_der = alturaRecursiva(root->der);

        return 1 + max(altura_izq, altura_der);
    }

    // Función recursiva para contar nodos
    int contarRecursivo(Nodo* root){

        if(root == nullptr){
            return 0;
        }

        int contar_izq = contarRecursivo(root->izq);
        int contar_der = contarRecursivo(root->der);

        return 1 + contar_izq + contar_der;
    }

    //>>>> MÍNIMO MÁXIMO <<<//

    // Función recursiva para encontrar el nodo mínimo
    Nodo* minimoRecursivo(Nodo* root){

        if(root == nullptr){
            return nullptr;
        }

        if(root->izq == nullptr){
            return root;
        }

        return minimoRecursivo(root->izq);
    }
    
    // Función recursiva para encontrar el nodo máximo
    Nodo* maximoRecursivo(Nodo* root){

        if(root == nullptr){
            return nullptr;
        }

        if(root->der == nullptr){
            return root;
        }
        
        return maximoRecursivo(root->der);
    }

    //>>>> RECORRIDOS <<<<//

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

    // Función recursiva para imprimir en inorder
    void imprimirInorderRecursivo(Nodo* root){
        
        if(root==nullptr){
            return;
        }

        imprimirInorderRecursivo(root->izq);
        std::cout << root->dat << " ";
        imprimirInorderRecursivo(root->der);
    }

    // Funicón recursiva para imprimir en postorder
    void imprimirPostorderRecursivo(Nodo* root){

        if(root==nullptr){
            return;
        }

        imprimirPostorderRecursivo(root->izq);
        imprimirPostorderRecursivo(root->der);
        std::cout << root->dat << " ";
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
    // Constructor del Árbol BST
    BST() : raiz(nullptr) {}

    // Destructor del Árbol BST
    ~BST() { liberarArbol(raiz); }

    // El usuario solo necesita poner el valor del nuevo nodo
    void insertar(Item val){
        insertarRecursivo(raiz, val);
    }
    bool eliminar(Item val){
        return eliminarRecursivo(raiz, val);
    }
    bool buscar(Item val){
        return buscarRecursivo(raiz, val);
    }
    Item predecesor(Item val){
    
        // Bandera para determinar si existe el nodo 'val'
        // Si no existe : no devolemos predecesor calculado
        // Si existe : devolvemos predecesor calculado
        bool encontrado = false;

        Nodo* pred = inorderPredecessor(raiz, nullptr, val, encontrado);

        if(encontrado == true){
            if(pred != nullptr){
                return pred->dat;
            }
        }
        return -1;  // Cambiar salida pues no hay distinción con tipo int
    }
    Item sucesor(Item val){

        // Bandera para determinar si existe el nodo 'val'
        // Si no existe : no devolemos predecesor calculado
        // Si existe : devolvemos predecesor calculado
        bool encontrado = false;

        Nodo* succ = inorderSuccessor(raiz, nullptr, val, encontrado);

        if(encontrado == true){
            if(succ != nullptr){
                return succ->dat;
            }
        }
        return -1;  // Cambiar salida pues no hay distinción con tipo int
    }
    // Nota: k>0 y <= a la cantidad de nodos
    Item kesimoMenor(int k){
        
        // Contador del recorrido inorder
        int cont = 0;
        // Valor de k-ésimo nodo
        Item kesimo_val;

        // Por referencia la función modifica a kesimo_val
        kesimoMenorRecursivo(raiz, k, kesimo_val, cont);

        return kesimo_val;
    }

    bool isBalanceado() { 
        return isBalancedRecursivo(raiz) >= 0;
    }
    int altura(){
        return alturaRecursiva(raiz);
    }
    int tamano(){
        return contarRecursivo(raiz);
    }

    // Imprimir Árbol en preorder
    void imprimirPreorder() {
        imprimirPreorderRecursivo(raiz);
        std::cout << "\n";
    }
    void imprimirInorder(){
        imprimirInorderRecursivo(raiz);
        std::cout << "\n";
    }
    void imprimirPostorder(){
        imprimirPostorderRecursivo(raiz);
        std::cout << "\n";
    }

};

int main(){

    // Cantidad de elementos a insertar
    size_t n;
    std::cin >> n;

    // Init del árbol
    BST mi_arbol;

    // Inserciones
    for(size_t i=0; i<n; i++){
        Item input;
        std::cin >> input;
        mi_arbol.insertar(input);
    }

    // std::cout << mi_arbol.buscar(4) << "\n";
    // std::cout << mi_arbol.eliminar(0) << "\n";
    // std::cout << mi_arbol.predecesor(4) << "\n";
    // std::cout << mi_arbol.sucesor(3) << "\n";

    // mi_arbol.imprimirInorder();
    // std::cout << mi_arbol.kesimoMenor(2) << "\n";
;
    return 0;
}