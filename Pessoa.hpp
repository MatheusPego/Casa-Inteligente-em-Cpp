#ifndef PESSOA_HPP
#define PESSOA_HPP

#include <string>

// Nível de acesso disponível para cada pessoa cadastrada.
enum class NivelPrivilegio {
    Admin = 1,
    Morador = 2,
    Crianca = 3
};

// Classe-base abstrata que reúne os dados comuns de adultos e crianças.
class Pessoa {
private:
    std::string nome;
    int idade;
    NivelPrivilegio privilegio;

protected:
    // Construtor protegido as pessoas devem ser instanciadas como Adulto ou Criança.
    Pessoa(const std::string& nome, int idade, NivelPrivilegio privilegio);

public:
    virtual ~Pessoa() = default;

    const std::string& getNome() const;
    int getIdade() const;
    NivelPrivilegio getPrivilegio() const;
    std::string getPrivilegioTexto() const;

    // Permite identificar a categoria sem depender do tipo concreto do objeto.
    virtual bool ehAdulto() const = 0;

    bool podeCadastrarDispositivo() const;
    bool podeCadastrarPessoa() const;
};

// Pessoa adulta, com pelo menos 18 anos e privilégio de Admin ou Morador.
class Adulto : public Pessoa {
public:
    Adulto(const std::string& nome, int idade, NivelPrivilegio privilegio);
    bool ehAdulto() const override;
};

// Criança, com menos de 18 anos e sem privilégios de adulto.
class Crianca : public Pessoa {
public:
    Crianca(const std::string& nome, int idade);
    bool ehAdulto() const override;
};

#endif // PESSOA_HPP