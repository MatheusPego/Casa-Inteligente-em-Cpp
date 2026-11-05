#ifndef PESSOA_HPP
#define PESSOA_HPP

#include <iostream>
#include <string>

class Pessoa {
protected:
    std::string nome;

public:
    Pessoa(std::string n);
    virtual ~Pessoa() = default;

    virtual void apresentar() const;
    std::string getNome() const;
};

#endif // PESSOA_HPP