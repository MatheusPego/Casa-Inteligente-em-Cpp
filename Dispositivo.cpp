#include "Dispositivo.hpp"
#include <iostream>

Dispositivo::Dispositivo(const std::string& nome, const std::string& comodo)
    : nome(nome), comodo(comodo), ligado(false) {}

std::string Dispositivo::getNome() const {
    return nome;
}

std::string Dispositivo::getComodo() const {
    return comodo;
}

bool Dispositivo::estaLigado() const {
    return ligado;
}

void Dispositivo::ligar() {
    ligado = true;
    std::cout << nome << " foi ligado.\n";
}

void Dispositivo::desligar() {
    ligado = false;
    std::cout << nome << " foi desligado.\n";
}

void Dispositivo::exibirStatus() const {
    std::cout << "[" << getTipo() << "] " << nome
              << " | Comodo: " << comodo
              << " | Estado: " << (ligado ? "Ligado" : "Desligado");
}

bool Dispositivo::usaBateria() const {
    return false;
}

void Dispositivo::recarregar() {
    std::cout << nome << " nao utiliza bateria.\n";
}