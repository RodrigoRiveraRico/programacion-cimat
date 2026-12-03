
#include <iostream>
#include <map>
#include <string>
#include <sstream>
#include <limits>   // Para numeric_limits


int main(){

    // Ini del mapa
    std::map<std::string, std::string> mapa;

    // n relaciones
    int n;
    std::cin >> n;

    for(int i=0; i<n; i++){
        std::string esp, eng;
        std::cin >> esp;
        std::cin >> eng;
        mapa.insert({esp, eng});
    }

    // Recorrer ordenado por clave
    // for (const auto& [esp, eng] : mapa) {
    //     std::cout << esp << " -> " << eng << "\n";
    // }

    // m palabras
    int m;
    std::cin >> m;

    std::string frase;
    
    // Limpia todo el búfer hasta el salto de línea
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, frase);

    std::stringstream ss(frase);
    std::string palabra;

    while(ss >> palabra){
        // Buscar de forma segura con find()
        auto it = mapa.find(palabra);
        if (it != mapa.end()) {
            std::cout << it->second << " ";
        }
        else{
            std::cout << palabra << " ";
        }
    }
    
    return 0;
}