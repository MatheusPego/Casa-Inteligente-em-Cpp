#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

#include "Dispositivo.hpp"
#include "DispositivosDerivados.hpp"
#include "Entrada.hpp"
#include "Pessoa.hpp"

void cadastrarPessoa(std::vector<Pessoa>& pessoas, bool primeiroCadastro) {
    std::cout << "\n--- Cadastro de Pessoa ---\n";
    std::string nome = lerTexto("Nome: ");

    NivelPrivilegio privilegio;
    if (primeiroCadastro) {
        privilegio = NivelPrivilegio::Admin;
        std::cout << "Nível definido automaticamente como Admin (primeiro usuário).\n";
    } else {
        std::cout << "1 - Admin | 2 - Morador | 3 - Criança\n";
        int op = lerInteiro("Escolha o nível de privilégio: ", 1, 3);
        privilegio = static_cast<NivelPrivilegio>(op);
    }

    pessoas.emplace_back(nome, privilegio);
    std::cout << "Pessoa \"" << nome << "\" cadastrada com sucesso!\n";
}

int selecionarPessoa(const std::vector<Pessoa>& pessoas) {
    std::cout << "\n--- Selecione o Usuario Ativo ---\n";
    for (std::size_t i = 0; i < pessoas.size(); ++i) {
        std::cout << (i + 1) << " - " << pessoas[i].getNome()
                  << " (" << pessoas[i].getPrivilegioTexto() << ")\n";
    }
    int escolha = lerInteiro("Numero do usuario: ", 1, static_cast<int>(pessoas.size()));
    return escolha - 1;
}

void cadastrarDispositivo(std::vector<std::unique_ptr<Dispositivo>>& dispositivos) {
    std::cout << "\n--- Cadastro de Dispositivo ---\n";
    std::cout << "1 - Luz Inteligente\n";
    std::cout << "2 - Cortina Inteligente\n";
    std::cout << "3 - Robo Aspirador\n";
    std::cout << "4 - Assistente Virtual\n";

    int tipo = lerInteiro("Escolha o tipo de dispositivo: ", 1, 4);
    std::string nome = lerTexto("Nome do dispositivo: ");
    std::string comodo = lerTexto("Comodo: ");

    if (tipo == 1) {
        int intensidade = lerInteiro("Intensidade inicial (0 a 100): ", 0, 100);
        dispositivos.push_back(std::make_unique<LuzInteligente>(nome, comodo, intensidade));
    } else if (tipo == 2) {
        std::cout << "1 - Fechada | 2 - Semiaberta | 3 - Aberta\n";
        int estado = lerInteiro("Estado inicial da cortina: ", 1, 3);
        dispositivos.push_back(std::make_unique<CortinaInteligente>(nome, comodo, static_cast<EstadoCortina>(estado)));
    } else if (tipo == 3) {
        int bateria = lerInteiro("Nivel inicial de bateria (0 a 100): ", 0, 100);
        dispositivos.push_back(std::make_unique<RoboAspirador>(nome, comodo, bateria));
    } else if (tipo == 4) {
        std::cout << "1 - Alexa | 2 - Google Assistente | 3 - Siri\n";
        int sis = lerInteiro("Tipo de assistente: ", 1, 3);
        int volume = lerInteiro("Volume inicial (0 a 100): ", 0, 100);
        dispositivos.push_back(std::make_unique<AssistenteVirtual>(nome, comodo, static_cast<TipoAssistente>(sis), volume));
    }

    std::cout << "Dispositivo \"" << nome << "\" cadastrado com sucesso!\n";
}

void listarDispositivos(const std::vector<std::unique_ptr<Dispositivo>>& dispositivos) {
    if (dispositivos.empty()) {
        std::cout << "\nNenhum dispositivo cadastrado ainda.\n";
        return;
    }

    std::cout << "\n--- Dispositivos Cadastrados ---\n";
    for (std::size_t i = 0; i < dispositivos.size(); ++i) {
        std::cout << (i + 1) << " - ";
        dispositivos[i]->exibirStatus();
    }
}

int selecionarDispositivo(const std::vector<std::unique_ptr<Dispositivo>>& dispositivos) {
    listarDispositivos(dispositivos);
    int escolha = lerInteiro("Escolha o numero do dispositivo: ", 1, static_cast<int>(dispositivos.size()));
    return escolha - 1;
}

int main() {
    std::vector<Pessoa> pessoas;
    std::vector<std::unique_ptr<Dispositivo>> dispositivos;

    std::cout << "------------------------------------------------------------------------\n";
    std::cout << "                       SISTEMA DE CASA INTELIGENTE                      \n";
    std::cout << "------------------------------------------------------------------------\n";
    std::cout << "Cadastro de usuários do sistema.\n";

    cadastrarPessoa(pessoas, true);
    while (lerInteiro("\nDeseja cadastrar outra pessoa? (1 - Sim / 0 - Nao): ", 0, 1) == 1) {
        cadastrarPessoa(pessoas, false);
    }

    int indiceUsuario = selecionarPessoa(pessoas);

    int opcao = -1;
    while (opcao != 0) {
        const Pessoa& usuarioAtual = pessoas[indiceUsuario];

        std::cout << "\n------------------------------------------------------------------------\n";
        std::cout << "Usuario atual: " << usuarioAtual.getNome()
                  << " (" << usuarioAtual.getPrivilegioTexto() << ")\n";
        std::cout << "------------------------------------------------------------------------\n";
        std::cout << "1 - Cadastrar dispositivo\n";
        std::cout << "2 - Listar dispositivos\n";
        std::cout << "3 - Usar dispositivo\n";
        std::cout << "4 - Ligar / Desligar dispositivo\n";
        std::cout << "5 - Recarregar bateria\n";
        std::cout << "6 - Trocar usuario ativo\n";
        std::cout << "7 - Cadastrar nova pessoa\n";
        std::cout << "0 - Sair\n";

        opcao = lerInteiro("Escolha uma opcao: ", 0, 7);

        if (opcao == 1) {
            if (usuarioAtual.podeCadastrarDispositivo()) {
                cadastrarDispositivo(dispositivos);
            } else {
                std::cout << "Acesso negado: Crianças não podem cadastrar dispositivos.\n";
            }
        } else if (opcao == 2) {
            listarDispositivos(dispositivos);
        } else if (opcao == 3) {
            if (dispositivos.empty()) {
                std::cout << "Nenhum dispositivo cadastrado. Cadastre um dispositivo primeiro (opção 1).\n";
            } else {
                int idx = selecionarDispositivo(dispositivos);
                dispositivos[idx]->usar();
            }
        } else if (opcao == 4) {
            if (dispositivos.empty()) {
                std::cout << "Nenhum dispositivo cadastrado. Cadastre um dispositivo primeiro (opção 1).\n";
            } else {
                int idx = selecionarDispositivo(dispositivos);
                if (dispositivos[idx]->estaLigado()) {
                    dispositivos[idx]->desligar();
                } else {
                    dispositivos[idx]->ligar();
                }
            }
        } else if (opcao == 5) {
            if (dispositivos.empty()) {
                std::cout << "Nenhum dispositivo cadastrado.\n";
            } else {
                int idx = selecionarDispositivo(dispositivos);
                dispositivos[idx]->recarregar();
            }
        } else if (opcao == 6) {
            indiceUsuario = selecionarPessoa(pessoas);
        } else if (opcao == 7) {
            if (usuarioAtual.podeCadastrarPessoa()) {
                cadastrarPessoa(pessoas, false);
            } else {
                std::cout << "Acesso negado: Apenas Admin pode cadastrar novas pessoas.\n";
            }
        } else if (opcao == 0) {
            std::cout << "Encerrando o sistema...\n";
        }
    }

    return 0;
}