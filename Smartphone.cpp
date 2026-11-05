#include "Smartphone.hpp"

Smartphone::Smartphone(std::string m, std::string mod, std::string n) : Dispositivo(m, mod, n) {}

void Smartphone::ligar() {
    ligado = true;
    std::cout << nome << "Ligado!" << std::endl;
}

void Smartphone::desligar() {
    ligado = false;
    std::cout << nome << "Desligado!" << std::endl;
}