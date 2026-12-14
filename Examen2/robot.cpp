#include <iostream>
#include <queue>    // Para prioriy_queue
#include <string>   // Para string

// Necesitamos almacenar una instrucción definida por int y string.
// Una estructura nos ayuda a guardar juntos estos dos tipo de datos.
struct Instruccion{
    std::string accion;
    int prioridad;

    // Sobrecarga del operador '<' para que la cola sepa cuál es mayor
    // Devuelve true si 'this' debe salir DESPUÉS que 'otro'
    bool operator<(const Instruccion& otro) const {
        if (prioridad != otro.prioridad) {
            return prioridad < otro.prioridad; // Mayor prioridad sale primero
        }
        return accion > otro.accion; // Desempate opcional: A-Z (menor string primero)
    }
};

int main(){

    // Init del montículo
    std::priority_queue<Instruccion> pq;

    // Aquí guardamos el input de la acción
    std::string accion; 

    // Aquí guardamos el input de la prioridad
    int prioridad;

    // Ciclo que se ejecuta hasta que se indica la condición de paro
    while(1){

        // Input de la acción
        std::cin >> accion;

        // Input de la prioridad
        std::cin >> prioridad;

        // -1 es EJECUTAR
        if(prioridad == -1){

            // Si está vacío imprimimos ERROR
            if(pq.size() == 0){
                std::cout << "ERROR\n";
                continue;
            }
            
            // Imprimimos instrucción de mayor prioridad
            std::cout << pq.top().accion << "\n";
            
            // Quitamos elemento del montículo
            pq.pop();
            
        }

        // 0 es FIN
        else if(prioridad == 0){
            break;
        }

        // Insertar
        else{
            // Inserta directamente construyendo la estructura en la cola
            pq.push({accion, prioridad});
        }
        
    }

    return 0;
}