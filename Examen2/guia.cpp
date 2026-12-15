
#include <string>
#include <map>
#include <iostream>

using namespace std;

// Función auxiliar para eliminar espacios en blanco antes y después de un string
string trim(const string& str) {

    size_t inicio = 0;
    size_t fin = str.size();

    // Buscar primer caracter que no sea espacio
    while (inicio < fin && str[inicio] == ' ') {
        inicio++;
    }

    // Buscar ultimo caracter que no sea espacio
    while (fin > inicio && str[fin - 1] == ' ') {
        fin--;
    }

    return str.substr(inicio, fin - inicio);
}

 class GuiaTelefonos
 {
    public:    
        GuiaTelefonos() : modificado(false) {};
        ~GuiaTelefonos() {}
        void cargarDatos(void);
        string buscarEntrada(const string& nombre) const;
        string insertarEntrada(const string& nombre, const string& numero);
        string modificarEntrada(const string& nombre, const string & numero);
        string eliminarEntrada(const string& nombre) ;
        void mostrarGuia();
    private:
        map<string, string> guia;
        bool modificado;
 };


int main(){

    // Init de la guía
    GuiaTelefonos guia;

    // Carga datos de la entrada
    guia.cargarDatos();

    // Mostrar guía
    guia.mostrarGuia();

    return 0;
}

void GuiaTelefonos::cargarDatos(void)
{

    // Cantidad de registros
    int n;

    // Cantidad de instrucciones
    int m;

    // Aquí guardamos el string de entrada
    string linea;

    // Input cantidad de registros
    cin >> n;

    // Ignorar salto de linea en el buffer
    cin.ignore();

    // Leer los n registros
    for(int i=0; i<n; i++){
        // Leer línea de entrada
        getline(cin, linea);

        // Quitamos los espacios en blanco iniciales y finales
        linea = trim(linea);

        // Buscar la posición de la coma
        int pos = linea.find(',');

        // String del nombre (inicio hasta la coma)
        string nombre = trim(linea.substr(0,pos));

        // String del teléfono (coma+1 hasta final)
        string telefono = trim(linea.substr(pos+1));

        // Insertar en la guía
        insertarEntrada(nombre, telefono);
    }

    // Input cantidad de instrucciones
    cin >> m;

    // Ignorar el salto de línea en el buffer
    cin.ignore();

    // Leer las m instrucciones
    for(int i=0; i<m; i++){
        // Leer línea de entrada
        getline(cin, linea);

        // Quitamos los espacios en blanco iniciales y finales
        linea = trim(linea);

        // Operación a realizar
        char op = linea[0];

        // Resto del string
        string resto = trim(linea.substr(1));

        // Operación borrar
        if(op == '-'){
            eliminarEntrada(trim(resto));
        }
        else if(op == '*' || op == '+'){
            // Posición de la coma
            int pos = resto.find(',');

            string nombre = trim(resto.substr(0, pos));
            string telefono = trim(resto.substr(pos+1));

            // Operación cambiar
            if(op == '*'){
                modificarEntrada(nombre, telefono);
            }

            // Operación agregar
            else{
                insertarEntrada(nombre, telefono);
            }
        }
    }
}

string GuiaTelefonos::buscarEntrada(const string& nombre) const {
    
    // Buscar en la guía
    auto it = guia.find(nombre);

    // Si no existe el registro : regresar cadena vacía
    if (it == guia.end()) {
        return "";
    }

    // Devolver teléfono
    return it->second;
}

std::string GuiaTelefonos::insertarEntrada(const std::string &nombre, const std::string &numero)
{
    // Insertar
    guia[nombre] = numero;

    // Indicar modificación
    modificado = true;
    
    // Devolver teléfono
    return guia[nombre];
}

string GuiaTelefonos::modificarEntrada(const string& nombre, const string& numero) {
    
    // Buscar en la guía
    auto it = guia.find(nombre);

    // Si no existe el registro : regresar cadena vacía
    if (it == guia.end()) {
        return "";
    }

    // Modificar teléfono
    it->second = numero;

    // Indicar modificación
    modificado = true;

    // Devolver teléfono
    return it->second;
}

string GuiaTelefonos::eliminarEntrada(const string& nombre) {

    // Buscar en la guía
    auto it = guia.find(nombre);

    // Si no existe el registro : regresar cadena vacía
    if (it == guia.end()) {
        return "";
    }

    // Almacenamos el teléfono anterior para devolverlo en el return
    string numeroAnterior = it->second;

    // Borrar
    guia.erase(it);

    // Indicar modificación
    modificado = true;

    // Devolver teléfono borrado
    return numeroAnterior;
}

void GuiaTelefonos::mostrarGuia() {

    // Mostrar tamaño de la guía
    cout << guia.size() << "\n";

    // Mostrar cada registro
    for (const auto par : guia) {
        cout << par.first << "," << par.second << "\n";
    }
}