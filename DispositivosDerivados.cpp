#include "DispositivosDerivados.hpp"
#include "Entrada.hpp"

#include <iostream>

// ---------------- LuzInteligente ----------------

// A luz guarda intensidade e temperatura de cor; intensidade zero significa desligada.
LuzInteligente::LuzInteligente(const std::string& nome, const std::string& comodo,
                               const std::string& marca, const std::string& modelo,
                               int intensidadeInicial, CorLuz corInicial)
    : Dispositivo(nome, comodo, marca, modelo),
      intensidade(intensidadeInicial),
      cor(corInicial) {
    ligado = (intensidade > 0);
}

std::string LuzInteligente::getCorTexto() const {
    if (cor == CorLuz::Fria) return "Fria";
    if (cor == CorLuz::Quente) return "Quente";
    return "Moderada";
}

std::string LuzInteligente::getTipo() const {
    return "Luz Inteligente";
}

void LuzInteligente::exibirStatus() const {
    Dispositivo::exibirStatus();
    std::cout << " | Intensidade: " << intensidade << "%"
              << " | Cor: " << getCorTexto() << "\n";
}

// Permite ao usuário ajustar a intensidade e escolher uma das três cores.
void LuzInteligente::usar() {
    intensidade = lerInteiro("Digite a nova intensidade da luz (0 a 100): ", 0, 100);

    std::cout << "1 - Luz fria | 2 - Luz moderada | 3 - Luz quente\n";
    cor = static_cast<CorLuz>(lerInteiro("Escolha a cor da luz: ", 1, 3));

    ligado = (intensidade > 0);
    std::cout << nome << " ajustada para " << intensidade
              << "% e luz " << getCorTexto() << ".\n";
}

// ---------------- CortinaInteligente ----------------

CortinaInteligente::CortinaInteligente(const std::string& nome,
                                       const std::string& comodo,
                                       const std::string& marca,
                                       const std::string& modelo,
                                       EstadoCortina estadoInicial)
    : Dispositivo(nome, comodo, marca, modelo), estado(estadoInicial) {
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
    std::cout << " | Posição: " << getEstadoTexto() << "\n";
}

// Permite escolher entre cortina fechada, semiaberta ou aberta.
void CortinaInteligente::usar() {
    ligado = true;

    std::cout << "1 - Fechada | 2 - Semiaberta | 3 - Aberta\n";
    int opcao = lerInteiro("Escolha a nova posição: ", 1, 3);
    estado = static_cast<EstadoCortina>(opcao);

    std::cout << nome << " agora está: " << getEstadoTexto() << ".\n";
}

// ---------------- RoboAspirador ----------------

RoboAspirador::RoboAspirador(const std::string& nome, const std::string& comodo,
                             const std::string& marca, const std::string& modelo,
                             int bateriaInicial)
    : Dispositivo(nome, comodo, marca, modelo), nivelBateria(bateriaInicial) {}

std::string RoboAspirador::getTipo() const {
    return "Robô Aspirador";
}

void RoboAspirador::exibirStatus() const {
    Dispositivo::exibirStatus();
    std::cout << " | Bateria: " << nivelBateria << "%\n";
}

// Cada uso consome 25 pontos percentuais de bateria, sem permitir valor negativo.
void RoboAspirador::usar() {
    if (nivelBateria == 0) {
        ligado = false;
        std::cout << nome << " está sem bateria. Precisa ser carregado antes de usar.\n";
        return;
    }

    ligado = true;
    nivelBateria = (nivelBateria > 25) ? nivelBateria - 25 : 0;

    std::cout << nome << " realizou a limpeza em " << comodo << ".\n";
    std::cout << "Nível de bateria: " << nivelBateria << "%\n";

    if (nivelBateria == 0) {
        ligado = false;
        std::cout << nome << " precisa ser carregado.\n";
    }
}

bool RoboAspirador::usaBateria() const {
    return true;
}

// A recarga simulada restaura a bateria para 100%.
void RoboAspirador::recarregar() {
    nivelBateria = 100;
    std::cout << nome << " recarregado. Nível de bateria: "
              << nivelBateria << "%\n";
}

// ---------------- AssistenteVirtual ----------------

AssistenteVirtual::AssistenteVirtual(const std::string& nome,
                                     const std::string& comodo,
                                     const std::string& marca,
                                     const std::string& modelo,
                                     TipoAssistente assistente,
                                     int volumeInicial)
    : Dispositivo(nome, comodo, marca, modelo),
      assistente(assistente),
      volume(volumeInicial) {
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
    std::cout << " | Sistema: " << getAssistenteTexto()
              << " | Volume: " << volume << "%\n";
}

// Simula a execução de um comando de voz e permite ajustar o volume.
void AssistenteVirtual::usar() {
    ligado = true;

    std::string comando = lerTexto("Digite o comando de voz: ");
    volume = lerInteiro("Ajuste o volume (0 a 100): ", 0, 100);

    std::cout << getAssistenteTexto() << " (" << nome << ") executou: \""
              << comando << "\" | Volume: " << volume << "%\n";
}

// ---------------- ArCondicionado ----------------

// A temperatura inicial é fornecida durante o cadastro do dispositivo.

ArCondicionado::ArCondicionado(const std::string& nome,
                               const std::string& comodo,
                               const std::string& marca,
                               const std::string& modelo,
                               int temperaturaInicial)
    : Dispositivo(nome, comodo, marca, modelo),
      temperatura(temperaturaInicial) {}

std::string ArCondicionado::getTipo() const {
    return "Ar-condicionado";
}

// Exibe os dados comuns e acrescenta a temperatura configurada.
void ArCondicionado::exibirStatus() const {
    Dispositivo::exibirStatus();
    std::cout << " | Temperatura: " << temperatura << " °C\n";
}

// Permite ajustar a temperatura somente quando o aparelho está ligado.
// Ligar e desligar continuam sendo operações herdadas de Dispositivo.
void ArCondicionado::usar() {
    if (!estaLigado()) {
        std::cout << nome
                  << " está desligado. Ligue o aparelho antes de ajustar a temperatura.\n";
        return;
    }

    temperatura = lerInteiro(
        "Defina a temperatura (16 a 30 °C): ", 16, 30
    );

    std::cout << nome << " ajustado para "
              << temperatura << " °C.\n";
}