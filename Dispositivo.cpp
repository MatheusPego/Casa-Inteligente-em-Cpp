#include "Dispositivo.hpp"

Dispositivo::Dispositivo(std::string m, std::string mod, std::string n) 
    : marca(m), modelo(mod), nome(n), ligado(false) {}

void Dispositivo::exibirInfo() const {
    std::cout << "Dispositivo: " << nome << " | Marca: " << marca << " | Modelo: " << modelo << std::endl;
}