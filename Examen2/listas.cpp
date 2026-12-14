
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
 * @brief Lista simplemente ligada
 * 
 * Lista de nodos
 */
class my_list {
private:
  Nodo *head;   /**< Apuntador al primer nodo de la lista */
  Nodo *tail;   /**< Apuntador al último nodo de la lista */
public:
    // Constructor
    my_list() : head(nullptr), tail(nullptr) {}
    // Destructor
    ~my_list() {clear();}

    // Función para vaciar toda la lista
    // OJO: Hay que tratar el caso de que la lista esté ciclada
    void clear(){

    // Detectar ciclo
    Nodo* lento = head;
    Nodo* rapido = head;

    while(rapido != nullptr && rapido->next != nullptr){

        lento = lento->next;
        rapido = rapido->next->next;

        if(lento == rapido){

            // Encontrar inicio del ciclo
            lento = head;

            while(lento != rapido){
                lento = lento->next;
                rapido = rapido->next;
            }

            // Buscar último nodo del ciclo
            Nodo* aux = lento;

            while(aux->next != lento){
                aux = aux->next;
            }

            // Romper ciclo
            aux->next = nullptr;

            break;
        }
    }

    // Liberar memoria
    while(head != nullptr){
        Nodo* aux = head;
        head = head->next;
        delete aux;
    }
}

    // Función para añadir un nuevo nodo al final de la lista O(1)
    void add(Item val){
        // Nuevo nodo
        Nodo* nuevo = new Nodo(val);

        // Caso : lista vacía
        if(head==nullptr){
            head = nuevo;
            tail = nuevo;
            return;
        }

        tail->next = nuevo;
        tail = nuevo;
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

    // Función para detectar ciclos O(n)
    bool detectarCiclo(){

        // índice lento : avanza un nodo por iteración
        Nodo* lento = head;

        // índice rápido : avanza dos nodos por iteración
        Nodo* rapido = head;

        // Si el índice rápido todavía está sobre la lista 
        // o puede moverse sobre ella
        while(rapido != nullptr && rapido->next != nullptr){

            // Primero mover el índice lento
            lento = lento->next;

            // Mover índice rápido
            rapido = rapido->next->next;

            // Si las direcciones de memoria coinciden : hay ciclo
            if(lento == rapido){
                return true;
            }
        }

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
