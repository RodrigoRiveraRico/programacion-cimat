
#include <iostream>
#include <stack>

typedef int Item;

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
    Nodo* raiz;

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

    void insertarIterativo(Nodo*& root, Item val){

        // Árbol vacío
        if(root == nullptr){
            root = new Nodo(val);
            return;
        }

        Nodo* actual = root;
        Nodo* padre = nullptr;

        while(actual != nullptr){

            padre = actual;

            if(val <= actual->dat){
                actual = actual->izq;
            }
            else{
                actual = actual->der;
            }
        }

        if(val <= padre->dat){
            padre->izq = new Nodo(val);
            return;
        }
        else{
            padre->der = new Nodo(val);
            return;
        }
    }

    void imprimirInorderRecursivo(Nodo* root){
        
        if(root==nullptr){
            return;
        }

        imprimirInorderRecursivo(root->izq);
        std::cout << root->dat << " ";
        imprimirInorderRecursivo(root->der);
    }

    void preOrderIterativo(Nodo* root){

        if(root == nullptr){
            return;
        }
        
        // ini stack
        std::stack<Nodo*> recorrido;

        recorrido.push(root);

        while(!recorrido.empty()){
            
        }


    }

    void inOrderIterativo(){}

    void postOrderIterativo(){}

public:
    BST() : raiz(nullptr) {}
    ~BST() { liberarArbol(raiz); }

    void insertar(Item val){
        insertarIterativo(raiz, val);
    }

    void imprimirInorder(){
        imprimirInorderRecursivo(raiz);
        std::cout << "\n";
    }

    // Métodos iterativos a desarrollar utilizando std::stack
    void preOrder(){
        preOrderIterativo(raiz);
    }
    void inOrder(){
        inOrderIterativo();
    }
    void postOrder(){
        postOrderIterativo();
    }
};


int main(){


    // ini del BST
    BST mi_arbol;

    mi_arbol.insertar(15);
    mi_arbol.insertar(10);
    mi_arbol.insertar(25);
    mi_arbol.insertar(10);
    mi_arbol.insertar(5);
    mi_arbol.insertar(20);

    mi_arbol.imprimirInorder();

    return 0;
}