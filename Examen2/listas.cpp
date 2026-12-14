
#include <iostream>

// Definición tipo de dato
typedef int Item;

/**
 * @brief Nodo
 * 
 * Nodos para lista simplemente ligada. 
 * Para guardar datos.
 */
class Nodo{
    public:
        Item dat;       /**< Dato */
        Nodo* next;     /**< Nodo siguiente */

        // Constructor
        Nodo(Item val) : dat(val), next(nullptr) {}
};

/**
 * @brief Nodo Visitado
 * 
 * Nodos para lista simplemente ligada. 
 * Para guardar direcciones de memoria de nodos visitados.
 */
class NodoVisitado{
    public:
    Nodo* direccion_nodo;       /**< Dirección de Nodo */
    NodoVisitado* next;         /**< NodoVisitado siguiente */

    // Constructor
    NodoVisitado(Nodo* ptr) : direccion_nodo(ptr), next(nullptr) {}
};

/**
 * @brief Lista simplemente ligada
 *
 * Lista de nodos visitados
 */
class ListaVisitados{
private:
    NodoVisitado* head;     /**< Apuntador al primer nodo de la lista */
    NodoVisitado* tail;     /**< Apuntador al último nodo de la lista */

public:
    // Constructor
    ListaVisitados() : head(nullptr), tail(nullptr) {}

    // Destructor
    ~ListaVisitados(){
        clear();
    }

    // Vaciar lista O(n)
    void clear(){
        while(head != nullptr){
            NodoVisitado* aux = head;
            head = head->next;
            delete aux;
        }

        tail = nullptr;
    }

    // Buscar dirección de memoria O(n)
    bool find(Nodo* ptr){
        NodoVisitado* aux = head;

        while(aux != nullptr){
            if(aux->direccion_nodo == ptr){
                return true;
            }
            aux = aux->next;
        }

        return false;
    }

    // Añadir dirección de memoria O(1)
    void add(Nodo* ptr){

        NodoVisitado* nuevo = new NodoVisitado(ptr);

        // Caso : lista vacía
        if(head == nullptr){
            head = nuevo;
            tail = nuevo;
            return;
        }

        // Caso: lista no vacía
        tail->next = nuevo;
        tail = nuevo;
    }
};

/**
 * @brief Lista simplemente ligada
 * 
 * Lista de nodos
 */
class my_list {
private:
  Nodo *head;   /**< Apuntador al primer nodo de la lista */
public:
    // Constructor
    my_list() : head(nullptr) {}
    // Destructor
    ~my_list() {clear();}

    // Función para vaciar toda la lista O(n)
    void clear() {
        // Eliminamos nodo por nodo desde el nodo en head hasta el nodo en tail.
        while(head != nullptr){
            Nodo *aux = head;
            head = head->next;
            delete aux;
        }
    }

    // Función para añadir un nuevo nodo al final de la lista O(n)
    void add(Item val){
        // Nuevo nodo
        Nodo* nuevo = new Nodo(val);

        // Caso : lista vacía
        if(head==nullptr){
            head = nuevo;
            return;
        }

        // Apuntador auxiliar
        Nodo* aux = head;

        // Nos movemos nodo por nodo hasta llegar al final de la lista
        while(aux->next != nullptr){
            aux = aux->next;
        }

        // Añadir nuevo nodo
        aux->next = nuevo;
    }

    // Función para imprimir la lista O(n)
    void print(){
        Nodo* aux = head;
        while(aux != nullptr){
            std::cout << aux->dat << " ";
            aux = aux->next;
        }
        std::cout << "\n";
    }

    // Función para buscar un nodo en particular O(n)
    bool find(Item val, Nodo*& nodo){
        // Apuntador auxiliar
        Nodo* aux = head;

        // Búsqueda
        while(aux != nullptr){
            if(aux->dat == val){
                nodo = aux;     /**< Asignación por referencia */
                return true;
            }
            aux = aux->next;
        }

        // Caso : no existe el nodo
        return false;
    }

    // Función que corrompe la lista generar un ciclo en el nodo dado O(n)
    void ciclar(Nodo* nodo){
        // Apuntador auxiliar
        Nodo* aux = nodo;   /**< Recorremos la lista desde el nodo con el que queremos ciclar */

        // Nos movemos al final de la lista
        while(aux->next!=nullptr){
            aux = aux->next;
        }
        // Ciclar
        aux->next = nodo;
    }

    // Función para detectar ciclos O(n^2)
    bool detectarCiclo(){

    // Lista de nodos visitados
    ListaVisitados visitados;

    // Apuntador auxiliar
    Nodo* aux = head;

    // Recorrer lista original
    while(aux != nullptr){

        // Verificar si ya visitamos este nodo
        if(visitados.find(aux) == true){
            return true;
        }

        // Registrar nodo visitado
        visitados.add(aux);

        // Avanzar al siguiente nodo
        aux = aux->next;
    }

    // No se encontró ningún ciclo
    return false;
}

};


int main(){

    // Cantidad de elementos en la lista
    int n;
    // Leer cantidad de elementos
    std::cin >> n;

    // Inicializar lista de nodos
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

    // -1 indica que no se cicla la lista
    if(id == -1){
        // No hacemos nada
    }
    // Intentamos ciclar la lista
    else{
        Nodo* el_nodo = nullptr;
        
        // Si el nodo existe : ciclar
        // Si el nodo no existe  : no hacer nada
        if(mi_lista.find(id, el_nodo) == true){
            mi_lista.ciclar(el_nodo);
        }
    }

    // Detección de ciclo
    std::cout << mi_lista.detectarCiclo();
    
    return 0;
}

/*
8  10 20 30 40 50 60 70 80 
*/