
#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <algorithm>    // Para transform
#include <cctype>       // Para tolower
#include <vector>


int main(){

    // Mapa
    // key : palabra
    // value : frecuencia
    std::map<std::string, int> dicc;

    // Leer texto
    std::string texto;
    std::getline(std::cin, texto);

    // Convertimos texto a minúsculas
    std::transform(texto.begin(), texto.end(), texto.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    // Dividir el texto en palabras usando los espacios en blanco como separadores
    std::stringstream ss(texto);
    std::string palabra;

    // Iteramos palabra por palabra
    while(ss >> palabra){

        // Si ya existe la palabra : aumentamos en uno la frecuencia
        if(dicc.find(palabra) != dicc.end()){
            dicc[palabra]++;
            // std::cout << "encontrada " << palabra << " : " << dicc[palabra] << "\n";
        }
        // Si no existe la palabra : la insertamos
        else{
            dicc.insert({palabra, 1});
            // std::cout << "insertada " << palabra << " : " << dicc[palabra] << "\n";
        }
    }

    // n búsquedas
    int n;
    std::cin >> n;

    // Vector de palabras a consultar
    std::vector<std::string> consultas;

    for(int i=0; i<n; i++){
        std::string consulta;
        std::cin >> consulta;

        // Las consultas también van en minúsculas
        std::transform(consulta.begin(), consulta.end(), consulta.begin(),
                   [](unsigned char c) { return std::tolower(c); });

        consultas.push_back(consulta);
    }

    // Orden lexicográfico
    std::sort(consultas.begin(), consultas.end());

    // Resultado de cada consulta
    // (cantidad de veces que aparece cada palabra de consulta en el texto)
    for(int i=0; i<n; i++){

        if(dicc.find(consultas[i]) != dicc.end()){

            std::cout << consultas[i] << " " << dicc[consultas[i]] << "\n";
        }
        else{
            std::cout << consultas[i] << " " << 0 << "\n";
        }

    }
    
    return 0;
}