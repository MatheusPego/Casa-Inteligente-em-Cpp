#include "Pessoa.hpp"

Pessoa::Pessoa(const std::string& nome, NivelPrivilegio privilegio)
    : nome(nome), privilegio(privilegio) {}

std::string Pessoa::getNome() const {
    return nome;
}

NivelPrivilegio Pessoa::getPrivilegio() const {
    return privilegio;
}

std::string Pessoa::getPrivilegioTexto() const {
    if (privilegio == NivelPrivilegio::Admin) return "Admin";
    if (privilegio == NivelPrivilegio::Morador) return "Morador";
    return "Criança";
}

bool Pessoa::podeCadastrarDispositivo() const {
    return privilegio == NivelPrivilegio::Admin || privilegio == NivelPrivilegio::Morador;
}

bool Pessoa::podeCadastrarPessoa() const {
    return privilegio == NivelPrivilegio::Admin;
}