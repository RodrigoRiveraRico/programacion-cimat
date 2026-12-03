
#include <iostream>

typedef int Item;

class Nodo{
    public:
        // Miembros
        Item dat;       /**< Dato */
        Nodo* next;      /**< Nodo siguiente */

        // Constructor
        Nodo(Item val) : dat(val), next(nullptr) {}
};

class my_list {
private:
  Nodo *head;   // apunta al primer nodo de la lista
public:
    my_list() : head(nullptr) {}
    ~my_list() {clear();}

    void clear() {
        // Eliminamos nodo por nodo desde el nodo en head hasta el nodo en tail.
        while(head != nullptr){
            Nodo *aux = head;
            head = head->next;
            delete aux;
        }
    }

    void add(Item val){

        if(head==nullptr){
            head = new Nodo(val);
            return;
        }

        Nodo* aux = head;

        while(aux->next != nullptr){
            aux = aux->next;
        }
        aux->next = new Nodo(val);
        return;
    }

    void print(){
        Nodo* aux = head;
        while(aux != nullptr){
            std::cout << aux->dat << " ";
            aux = aux->next;
        }
        std::cout << "\n";
    }

    bool find(Item val, Nodo*& nodo){
        if(head == nullptr){
            return false;
        }

        Nodo* aux = head;
        while(aux != nullptr){
            if(aux->dat == val){
                nodo = aux;
                return true;
            }
            aux = aux->next;
        }
        return false;
    }

    void ciclar(Nodo* nodo){
        Nodo* aux;

        while(aux->next!=nullptr){
            aux = aux->next;
        }
        aux->next = nodo;
    }
};



int main(){

    int n;
    std::cin >> n;

    // Inicializar lista
    my_list mi_lista;

    // Llenar lista
    for(int i=0; i<n; i++){
        int input;
        std::cin >> input;
        mi_lista.add(input);
    }

    // id del nodo a ciclar
    int id;
    std::cin >> id;

    if(id == -1){
        std::cout << 0;
    }
    else{
        Nodo* el_nodo = nullptr;
        
        // Si el nodo existe : ciclar
        // Si el nodo no existe  : no hacer nada
        if(mi_lista.find(id, el_nodo) == true){
            mi_lista.ciclar(el_nodo);
        }

        std::cout << 1;
    }
    
    return 0;
}

/*
8  10 20 30 40 50 60 70 80 
*/