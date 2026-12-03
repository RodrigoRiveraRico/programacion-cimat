
#include <iostream>
#include <vector>       // Para std::vector
#include <string>       // Para std::string
#include <algorithm>    // Para std::find

class HashTable {
private:
    static const int TABLE_SIZE = 103; // Este table size nos da una carga de
                                        // aproximadamente 3 por cubeta
                                        // (dada la restricción N <= 300).
                                        // Es número primo,
                                        // las potencias de 2 cercanas: 64 y 128.

    static const long long BASE = 31;  // Un primo mayor que 26 (tamaño de alfabeto)

    // Aquí puedes usar listas ligadas
    // si lo deseas.
    std::vector<std::vector<std::string>> buckets;

    // Aquí puedes cambiarlo por
    // función hash de multiplicación
    // si lo deseas
    int division_hash(const std::string &s) const {
    long long hash_valor = 0;

    for(char c : s){
        // Se usa long long para evitar desbordamiento antes del módulo
        hash_valor = (hash_valor * BASE + static_cast<unsigned char>(c)) % TABLE_SIZE;
    }

    return static_cast<int>(hash_valor);
    }

    public:
    HashTable() : buckets(TABLE_SIZE) {}

    void insert(const std::string &s) {
        
        int index = division_hash(s);

        if(contains(s)==true){
            return;
        }
        else{
            buckets[index].push_back(s);
        }
    }

    bool contains(const std::string &s) const {
    
        int index = division_hash(s);

        // Buscamos existencia de s en el vector
        auto it = std::find(buckets[index].begin(), buckets[index].end(), s);
        if(it != buckets[index].end()){
            // El elemento s ya existe
            return true;
        }
        else{
            // El elemento s no existe
            // Lo añadimos al final del vector
            return false;
        }
    }
};


int main(){

    HashTable mi_tabla;

    // N inserciones
    int N;
    std::cin >> N;

    // Q consultas
    int Q;
    std::cin >> Q;

    // Inserciones
    for(int i=0; i<N; i++){
        std::string n;
        std::cin >> n;
        mi_tabla.insert(n);
    }

    // Consultas
    for(int i=0; i<Q; i++){
        std::string q;
        std::cin >> q;
        
        if(mi_tabla.contains(q) == true){
            std::cout << "SI" << "\n";
        }
        else{
            std::cout << "NO" << "\n";
        }
    }

    return 0;
}