#ifndef DISPOSITIVO_HPP
#define DISPOSITIVO_HPP

#include <string>

// Classe-base abstrata para os dispositivos da casa.
class Dispositivo {
protected:
    std::string nome;
    std::string comodo;
    std::string marca;
    std::string modelo;
    bool ligado;

public:
    Dispositivo(const std::string& nome, const std::string& comodo,
                const std::string& marca, const std::string& modelo);
    virtual ~Dispositivo() = default;

    const std::string& getNome() const;
    const std::string& getComodo() const;
    const std::string& getMarca() const;
    const std::string& getModelo() const;
    bool estaLigado() const;

    // Altera o estado simulado do dispositivo.
    void ligar();
    void desligar();

    // Cada dispositivo informa seu tipo e implementa sua própria ação de uso.
    virtual std::string getTipo() const = 0;
    virtual void exibirStatus() const;
    virtual void usar() = 0;

    // Nem todos os dispositivos usam bateria; robôs podem redefinir estes métodos.
    virtual bool usaBateria() const;
    virtual void recarregar();
};

#endif // DISPOSITIVO_HPP