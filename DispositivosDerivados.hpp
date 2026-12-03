#ifndef DISPOSITIVOS_DERIVADOS_HPP
#define DISPOSITIVOS_DERIVADOS_HPP

#include "Dispositivo.hpp"
#include <string>

enum class EstadoCortina {
    Fechada = 1,
    Semiaberta = 2,
    Aberta = 3
};

enum class TipoAssistente {
    Alexa = 1,
    GoogleAssistente = 2,
    Siri = 3
};

class LuzInteligente : public Dispositivo {
private:
    int intensidade;

public:
    LuzInteligente(const std::string& nome, const std::string& comodo, int intensidadeInicial);
    std::string getTipo() const override;
    void exibirStatus() const override;
    void usar() override;
};

class CortinaInteligente : public Dispositivo {
private:
    EstadoCortina estado;
    std::string getEstadoTexto() const;

public:
    CortinaInteligente(const std::string& nome, const std::string& comodo, EstadoCortina estadoInicial);
    std::string getTipo() const override;
    void exibirStatus() const override;
    void usar() override;
};

class RoboAspirador : public Dispositivo {
private:
    int nivelBateria;

public:
    RoboAspirador(const std::string& nome, const std::string& comodo, int bateriaInicial);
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
    AssistenteVirtual(const std::string& nome, const std::string& comodo, TipoAssistente assistente, int volumeInicial);
    std::string getTipo() const override;
    void exibirStatus() const override;
    void usar() override;
};


#endif // DISPOSITIVOS_DERIVADOS_HPP