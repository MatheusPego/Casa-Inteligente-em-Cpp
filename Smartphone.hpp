#ifndef SMARTPHONE_HPP
#define SMARTPHONE_HPP

#include "Dispositivo.hpp"

class Smartphone : public Dispositivo {
public:
    Smartphone(std::string m, std::string mod, std::string n);

    // Sobrescrita obrigatória dos métodos abstratos
    void ligar() override;
    void desligar() override;
};

#endif // SMARTPHONE_HPP