
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

int main(){

    std::string accion;
    int prioridad;

    std::map<int, std::string> dic;

    // std::vector<std::string> acciones;
    std::vector<int> prioridades;

    while(1){
        
        std::cin >> accion;
        std::cin >> prioridad;

        dic[prioridad] = accion;

        if(prioridad == -1){

            if(prioridades.size() == 0){
                std::cout << "ERROR\n";
                continue;
            }

            std::pop_heap (prioridades.begin(), prioridades.end()); 
            std::cout << dic[prioridades.back()] << "\n";
            prioridades.pop_back();
            continue;
        }
        else if(prioridad == 0){
            break;
        }

        prioridades.push_back(prioridad);

        std::make_heap (prioridades.begin(), prioridades.end());

      
    }
    return 0;
}