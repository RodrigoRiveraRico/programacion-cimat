
#include <string>
#include <map>
#include <iostream>

 class GuiaTelefonos
 {
    public:    
        GuiaTelefonos();
        ~GuiaTelefonos();
        void cargarDatos(void);
        std::string buscarEntrada(const std::string& nombre) const;
        std::string insertarEntrada(const std::string& nombre, const std::string& numero);
        std::string modificarEntrada(const std::string& nombre, const std::string & numero);
        std::string eliminarEntrada(const std::string& nombre) ;
        void mostrarGuia();
    private:
        std::map<std::string, std::string> guia;
        bool modificado;
 };


int main(){

    GuiaTelefonos guia();


    return 0;
}

std::string GuiaTelefonos::buscarEntrada(const std::string &nombre) const
{

    

    return std::string();
}
