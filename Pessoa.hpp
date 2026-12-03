#ifndef PESSOA_HPP
#define PESSOA_HPP

#include <string>

enum class NivelPrivilegio {
    Admin = 1,
    Morador = 2,
    Convidado = 3
};

class Pessoa {
private:
    std::string nome;
    NivelPrivilegio privilegio;

public:
    Pessoa(const std::string& nome, NivelPrivilegio privilegio);

    std::string getNome() const;
    NivelPrivilegio getPrivilegio() const;
    std::string getPrivilegioTexto() const;

    bool podeCadastrarDispositivo() const;
    bool podeCadastrarPessoa() const;
};

#endif // PESSOA_HPP