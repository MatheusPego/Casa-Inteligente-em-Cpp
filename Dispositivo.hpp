#ifndef DISPOSITIVO_HPP
#define DISPOSITIVO_HPP

#include <string>

class Dispositivo {
protected:
    std::string nome;
    std::string comodo;
    bool ligado;

public:
    Dispositivo(const std::string& nome, const std::string& comodo);
    virtual ~Dispositivo() = default;

    std::string getNome() const;
    std::string getComodo() const;
    bool estaLigado() const;

    void ligar();
    void desligar();

    virtual std::string getTipo() const = 0;
    virtual void exibirStatus() const;
    virtual void usar() = 0;

    virtual bool usaBateria() const;
    virtual void recarregar();
};

#endif // DISPOSITIVO_HPP