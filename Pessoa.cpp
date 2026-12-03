#include "Pessoa.hpp"

Pessoa::Pessoa(std::string n) : nome(n) {}

void Pessoa::apresentar() const {
    std::cout << "Nome: " << nome << "." << std::endl;
}

std::string Pessoa::getNome() const {
    return nome;
}