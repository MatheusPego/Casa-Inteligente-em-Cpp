#ifndef DISPOSITIVO_HPP
#define DISPOSITIVO_HPP

#include <iostream>
#include <string>

class Dispositivo {
protected:
    std::string marca;
    std::string modelo;
    std::string nome;
    bool ligado;

public:
    Dispositivo(std::string m, std::string mod, std::string n);
    virtual ~Dispositivo() = default;

    // Métodos virtuais puros (o que torna a classe abstrata)
    virtual void ligar() = 0;
    virtual void desligar() = 0;

    void exibirInfo() const;
};

#endif // DISPOSITIVO_HPP