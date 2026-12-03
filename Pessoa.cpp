#include "Pessoa.hpp"

#include <stdexcept>

// Inicializa os dados comuns e impede nomes vazios ou idades fora do intervalo válido.
Pessoa::Pessoa(const std::string& nome, int idade, NivelPrivilegio privilegio)
    : nome(nome), idade(idade), privilegio(privilegio) {
    if (nome.empty()) {
        throw std::invalid_argument("O nome da pessoa não pode ficar vazio.");
    }
    if (idade < 0 || idade > 120) {
        throw std::invalid_argument("A idade deve estar entre 0 e 120 anos.");
    }
}

const std::string& Pessoa::getNome() const {
    return nome;
}

int Pessoa::getIdade() const {
    return idade;
}

NivelPrivilegio Pessoa::getPrivilegio() const {
    return privilegio;
}

// Converte o privilégio em texto para exibição na interface.
std::string Pessoa::getPrivilegioTexto() const {
    if (privilegio == NivelPrivilegio::Admin) return "Admin";
    if (privilegio == NivelPrivilegio::Morador) return "Morador";
    return "Criança";
}

// Crianças não podem cadastrar dispositivos.
bool Pessoa::podeCadastrarDispositivo() const {
    return privilegio != NivelPrivilegio::Crianca;
}

// Somente administradores podem cadastrar novas pessoas pela interface.
bool Pessoa::podeCadastrarPessoa() const {
    return privilegio == NivelPrivilegio::Admin;
}

Adulto::Adulto(const std::string& nome, int idade, NivelPrivilegio privilegio)
    : Pessoa(nome, idade, privilegio) {
    if (idade < 18 || privilegio == NivelPrivilegio::Crianca) {
        throw std::invalid_argument(
            "Adultos devem ter 18 anos ou mais e privilégio de adulto."
        );
    }
}

bool Adulto::ehAdulto() const {
    return true;
}

Crianca::Crianca(const std::string& nome, int idade)
    : Pessoa(nome, idade, NivelPrivilegio::Crianca) {
    if (idade >= 18) {
        throw std::invalid_argument("Crianças devem ter menos de 18 anos.");
    }
}

bool Crianca::ehAdulto() const {
    return false;
}