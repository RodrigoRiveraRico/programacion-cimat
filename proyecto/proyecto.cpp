
#include <iostream>
#include <random>
#include <vector>
#include <iomanip>

static unsigned int semilla = 42;

class Ising{
private:
    int L = 5;          // Tamaño L*L de la red
    float temp = 2.0;   // Temperatura del sistema
    std::vector<std::vector<int>> red;

    void MC_metropolis(double beta){
        std::mt19937 gen(semilla);
        std::uniform_int_distribution<> dist(0,L-1);    // [0, L)
        for(auto fila : red){
            for(auto spin : fila){
                int x = dist(gen);  // Índice aleatorio (fila)
                int y = dist(gen);  // Índice aleatorio (columna)
                int spin_val = red[x][y];
                int spin_flip = -1 * spin_val;
                int vecinos_cercanos = red[(x+1)%L][y] 
                                        + red[x][(y+1)%L]
                                        + red[(x-1)%L][y]
                                        + red[x][(y-1)%L];
                int ene_spin = 2 * spin_val * vecinos_cercanos; // Energía del spin

                if(ene_spin < 0){
                    spin_val = spin_flip;
                }
                else{
                    std::uniform_int_distribution<> unif(0,1);
                    if(unif(gen) < exp(-ene_spin*beta)){
                        spin_val = spin_flip;
                    }
                }
                red[x][y] = spin_val;
            }
        }
    }

public:
    // Constructor
    Ising() : red(L, std::vector<int>(L)) {
        // std::random_device rd;
        // unsigned int semilla = 42;
        std::mt19937 gen(semilla);
        std::uniform_int_distribution<> dist(0,1);
        for(auto& fila : red){
            for(auto& spin_val : fila){
                spin_val = dist(gen) * 2 - 1;   // Valores -1 u +1
            }
        }
    }

    void simular(){
        MC_metropolis(1.0/temp);
    }


    void printred(){
        for(auto fila : red){
            for(auto val : fila){
                std::cout << std::setfill(' ') << std::setw(3) << val << " ";
            }
            std::cout << std::endl;
        }
    }

};

int main(){

    Ising ising;

    ising.printred();

    ising.simular();

    std::cout << std::endl;

    ising.printred();

    return 0;
}