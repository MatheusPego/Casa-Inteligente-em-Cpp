#include "DispositivosDerivados.hpp"
#include "Entrada.hpp"
#include <iostream>

// ---------------- LuzInteligente ----------------

LuzInteligente::LuzInteligente(const std::string& nome, const std::string& comodo, int intensidadeInicial)
    : Dispositivo(nome, comodo), intensidade(intensidadeInicial) {
    if (intensidade > 0) {
        ligado = true;
    }
}

std::string LuzInteligente::getTipo() const {
    return "Luz Inteligente";
}

void LuzInteligente::exibirStatus() const {
    Dispositivo::exibirStatus();
    std::cout << " | Intensidade: " << intensidade << "%\n";
}

void LuzInteligente::usar() {
    intensidade = lerInteiro("Digite a nova intensidade da luz (0 a 100): ", 0, 100);
    ligado = (intensidade > 0);
    std::cout << nome << " ajustada para " << intensidade << "%.\n";
}

// ---------------- CortinaInteligente ----------------

CortinaInteligente::CortinaInteligente(const std::string& nome, const std::string& comodo, EstadoCortina estadoInicial)
    : Dispositivo(nome, comodo), estado(estadoInicial) {
    ligado = true;
}

std::string CortinaInteligente::getEstadoTexto() const {
    if (estado == EstadoCortina::Fechada) return "Fechada";
    if (estado == EstadoCortina::Semiaberta) return "Semiaberta";
    return "Aberta";
}

std::string CortinaInteligente::getTipo() const {
    return "Cortina Inteligente";
}

void CortinaInteligente::exibirStatus() const {
    Dispositivo::exibirStatus();
    std::cout << " | Posicao: " << getEstadoTexto() << "\n";
}

void CortinaInteligente::usar() {
    ligado = true;
    std::cout << "1 - Fechada | 2 - Semiaberta | 3 - Aberta\n";
    int op = lerInteiro("Escolha a nova posicao: ", 1, 3);
    estado = static_cast<EstadoCortina>(op);
    std::cout << nome << " agora esta: " << getEstadoTexto() << ".\n";
}

// ---------------- RoboAspirador ----------------

RoboAspirador::RoboAspirador(const std::string& nome, const std::string& comodo, int bateriaInicial)
    : Dispositivo(nome, comodo), nivelBateria(bateriaInicial) {}

std::string RoboAspirador::getTipo() const {
    return "Robo Aspirador";
}

void RoboAspirador::exibirStatus() const {
    Dispositivo::exibirStatus();
    std::cout << " | Bateria: " << nivelBateria << "%\n";
}

void RoboAspirador::usar() {
    if (nivelBateria < 25) {
        std::cout << nome << " nao tem bateria suficiente para limpar.\n";
        std::cout << "Nivel de bateria: " << nivelBateria << "%\n";
        return;
    }

    ligado = true;
    nivelBateria -= 25;

    std::cout << nome << " realizou a limpeza em " << comodo << ".\n";
    std::cout << "Nivel de bateria: " << nivelBateria << "%\n";
}

bool RoboAspirador::usaBateria() const {
    return true;
}

void RoboAspirador::recarregar() {
    nivelBateria = 100;
    std::cout << nome << " recarregado. Nivel de bateria: " << nivelBateria << "%\n";
}

// ---------------- AssistenteVirtual ----------------

AssistenteVirtual::AssistenteVirtual(const std::string& nome, const std::string& comodo, TipoAssistente assistente, int volumeInicial)
    : Dispositivo(nome, comodo), assistente(assistente), volume(volumeInicial) {
    ligado = true;
}

std::string AssistenteVirtual::getAssistenteTexto() const {
    if (assistente == TipoAssistente::Alexa) return "Alexa";
    if (assistente == TipoAssistente::GoogleAssistente) return "Google Assistente";
    return "Siri";
}

std::string AssistenteVirtual::getTipo() const {
    return "Assistente Virtual";
}

void AssistenteVirtual::exibirStatus() const {
    Dispositivo::exibirStatus();
    std::cout << " | Sistema: " << getAssistenteTexto() << " | Volume: " << volume << "%\n";
}

void AssistenteVirtual::usar() {
    ligado = true;
    std::string comando = lerTexto("Digite o comando de voz: ");
    volume = lerInteiro("Ajuste o volume (0 a 100): ", 0, 100);
    std::cout << getAssistenteTexto() << " (" << nome << ") executou: \""
              << comando << "\" | Volume: " << volume << "%\n";
}