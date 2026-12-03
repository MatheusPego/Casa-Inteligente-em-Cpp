#ifndef DISPOSITIVOS_DERIVADOS_HPP
#define DISPOSITIVOS_DERIVADOS_HPP

#include "Dispositivo.hpp"

#include <string>

// Estados possíveis da cortina inteligente.
enum class EstadoCortina {
    Fechada = 1,
    Semiaberta = 2,
    Aberta = 3
};

// Assistentes virtuais simulados pelo programa.
enum class TipoAssistente {
    Alexa = 1,
    GoogleAssistente = 2,
    Siri = 3
};

// Temperaturas de cor disponíveis para a luz inteligente.
enum class CorLuz {
    Fria = 1,
    Moderada = 2,
    Quente = 3
};

class LuzInteligente : public Dispositivo {
private:
    int intensidade;
    CorLuz cor;

    std::string getCorTexto() const;

public:
    LuzInteligente(const std::string& nome, const std::string& comodo,
                   const std::string& marca, const std::string& modelo,
                   int intensidadeInicial, CorLuz corInicial);

    std::string getTipo() const override;
    void exibirStatus() const override;
    void usar() override;
};

class CortinaInteligente : public Dispositivo {
private:
    EstadoCortina estado;

    std::string getEstadoTexto() const;

public:
    CortinaInteligente(const std::string& nome, const std::string& comodo,
                       const std::string& marca, const std::string& modelo,
                       EstadoCortina estadoInicial);

    std::string getTipo() const override;
    void exibirStatus() const override;
    void usar() override;
};

class RoboAspirador : public Dispositivo {
private:
    int nivelBateria;

public:
    RoboAspirador(const std::string& nome, const std::string& comodo,
                  const std::string& marca, const std::string& modelo,
                  int bateriaInicial);

    std::string getTipo() const override;
    void exibirStatus() const override;
    void usar() override;
    bool usaBateria() const override;
    void recarregar() override;
};

class AssistenteVirtual : public Dispositivo {
private:
    TipoAssistente assistente;
    int volume;

    std::string getAssistenteTexto() const;

public:
    AssistenteVirtual(const std::string& nome, const std::string& comodo,
                      const std::string& marca, const std::string& modelo,
                      TipoAssistente assistente, int volumeInicial);

    std::string getTipo() const override;
    void exibirStatus() const override;
    void usar() override;
};

// Ar-condicionado com temperatura ajustável e estado ligado/desligado
class ArCondicionado : public Dispositivo {
private:
    int temperatura;

public:
    ArCondicionado(const std::string& nome, const std::string& comodo,
                   const std::string& marca, const std::string& modelo,
                   int temperaturaInicial);

    std::string getTipo() const override;
    void exibirStatus() const override;
    void usar() override;
};

#endif // DISPOSITIVOS_DERIVADOS_HPP