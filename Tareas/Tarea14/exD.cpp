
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

    void preOrderIterativo(Nodo* root){

        if(root == nullptr){
            return;
        }
        
        // ini stack
        std::stack<Nodo*> st;

        st.push(root);

        while(!st.empty()){
            Nodo* nodo = st.top();
            st.pop();
            std::cout << nodo->dat << " ";

            if(nodo->der != nullptr){
                st.push(nodo->der);
            }

            if(nodo->izq != nullptr){
                st.push(nodo->izq);
            }
        }
    }

    void inOrderIterativo(Nodo* root){
        
        std::stack<Nodo*> st;

        Nodo* nodo = root;

        while(nodo != nullptr || !st.empty()){

            while(nodo != nullptr){
                st.push(nodo);
                nodo = nodo->izq;
            }

            nodo = st.top();
            st.pop();
            std::cout << nodo->dat << " ";

            nodo = nodo->der;
        }
    }

    void postOrderIterativo(Nodo* root) {
        std::stack<Nodo*> st;
        Nodo* nodo = root;
        Nodo* ultimoVisitado = nullptr;

        while (nodo != nullptr || !st.empty()) {
            while (nodo != nullptr) {
                st.push(nodo);
                nodo = nodo->izq;
            }

            Nodo* tope = st.top();

            if (tope->der != nullptr && tope->der != ultimoVisitado) {
                nodo = tope->der;
            } else {
                st.pop();
                std::cout << tope->dat << " ";
                ultimoVisitado = tope;
                nodo = nullptr;        
            }
        }
    }

public:
    BST() : raiz(nullptr) {}
    ~BST() { liberarArbol(raiz); }

    void insertar(Item val){
        insertarIterativo(raiz, val);
    }

    // Métodos iterativos a desarrollar utilizando std::stack
    void preOrder(){
        preOrderIterativo(raiz);
        std::cout << std::endl;
    }
    void inOrder(){
        inOrderIterativo(raiz);
        std::cout << std::endl;
    }
    void postOrder(){
        postOrderIterativo(raiz);
        std::cout << std::endl;
    }
};


int main(){

    // ini del BST
    BST mi_arbol;

    int n;
    std::cin >> n;

    for(int i=0; i<n; i++){
        Item dato;
        std::cin >> dato;
        mi_arbol.insertar(dato);
    }

    mi_arbol.preOrder();
    mi_arbol.inOrder();
    mi_arbol.postOrder();    

    return 0;
}