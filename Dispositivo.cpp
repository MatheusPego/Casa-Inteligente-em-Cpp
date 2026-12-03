#include "Dispositivo.hpp"

#include <iostream>

// Todos os dispositivos começam desligados e guardam seus dados de identificação.
Dispositivo::Dispositivo(const std::string& nome, const std::string& comodo,
                         const std::string& marca, const std::string& modelo)
    : nome(nome), comodo(comodo), marca(marca), modelo(modelo), ligado(false) {}

const std::string& Dispositivo::getNome() const {
    return nome;
}

const std::string& Dispositivo::getComodo() const {
    return comodo;
}

const std::string& Dispositivo::getMarca() const {
    return marca;
}

const std::string& Dispositivo::getModelo() const {
    return modelo;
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

// Exibe os dados comuns; as classes derivadas acrescentam seu próprio estado.
void Dispositivo::exibirStatus() const {
    std::cout << "[" << getTipo() << "] " << nome
              << " | Cômodo: " << comodo
              << " | Marca: " << marca
              << " | Modelo: " << modelo
              << " | Estado: " << (ligado ? "Ligado" : "Desligado");
}

bool Dispositivo::usaBateria() const {
    return false;
}

void Dispositivo::recarregar() {
    std::cout << nome << " não utiliza bateria.\n";
}