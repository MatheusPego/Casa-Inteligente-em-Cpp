#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

#include "Dispositivo.hpp"
#include "DispositivosDerivados.hpp"
#include "Entrada.hpp"
#include "Pessoa.hpp"

// Confere se já existe pelo menos um adulto cadastrado.
bool existeAdulto(const std::vector<std::unique_ptr<Pessoa>>& pessoas) {
    for (const auto& pessoa : pessoas) {
        if (pessoa->ehAdulto()) {
            return true;
        }
    }
    return false;
}

// Cadastra uma pessoa de acordo com sua idade e valida a presença de um adulto.
bool cadastrarPessoa(std::vector<std::unique_ptr<Pessoa>>& pessoas,
                     bool primeiroCadastro) {
    std::cout << "\n--- Cadastro de Pessoa ---\n";
    std::string nome = lerTexto("Nome: ");

    // O primeiro usuário precisa ser adulto para garantir a regra da casa.
    const int idadeMinima = primeiroCadastro ? 18 : 0;
    const std::string mensagemIdade = primeiroCadastro
        ? "Idade do primeiro usuário (deve ser maior de idade): "
        : "Idade: ";
    int idade = lerInteiro(mensagemIdade, idadeMinima, 120);

    if (idade < 18) {
        if (!existeAdulto(pessoas)) {
            std::cout << "Cadastro recusado: uma criança não pode existir "
                         "no sistema sem um adulto.\n";
            return false;
        }

        pessoas.emplace_back(std::make_unique<Crianca>(nome, idade));
        std::cout << "Criança cadastrada com sucesso!\n";
        return true;
    }

    NivelPrivilegio privilegio = NivelPrivilegio::Admin;
    if (primeiroCadastro) {
        std::cout << "Nível definido automaticamente como Admin "
                     "(primeiro usuário adulto).\n";
    } else {
        std::cout << "1 - Admin | 2 - Morador\n";
        privilegio = static_cast<NivelPrivilegio>(
            lerInteiro("Escolha o nível de privilégio: ", 1, 2)
        );
    }

    pessoas.emplace_back(std::make_unique<Adulto>(nome, idade, privilegio));
    std::cout << "Adulto \"" << nome << "\" cadastrado com sucesso!\n";
    return true;
}

// Mostra as pessoas cadastradas e retorna o índice do usuário selecionado.
int selecionarPessoa(const std::vector<std::unique_ptr<Pessoa>>& pessoas) {
    std::cout << "\n--- Selecione o Usuário Ativo ---\n";
    for (std::size_t i = 0; i < pessoas.size(); ++i) {
        std::cout << (i + 1) << " - " << pessoas[i]->getNome()
                  << " (" << pessoas[i]->getIdade() << " anos, "
                  << pessoas[i]->getPrivilegioTexto() << ")\n";
    }

    int escolha = lerInteiro(
        "Número do usuário: ", 1, static_cast<int>(pessoas.size())
    );
    return escolha - 1;
}

// Cria o tipo de dispositivo escolhido e solicita seus dados de identificação.
void cadastrarDispositivo(
    std::vector<std::unique_ptr<Dispositivo>>& dispositivos
) {
    std::cout << "\n--- Cadastro de Dispositivo ---\n";
    std::cout << "1 - Luz Inteligente\n";
    std::cout << "2 - Cortina Inteligente\n";
    std::cout << "3 - Robô Aspirador\n";
    std::cout << "4 - Assistente Virtual (Alexa/Google/Siri)\n";
    std::cout << "5 - Ar-condicionado\n";

    int tipo = lerInteiro("Escolha o tipo de dispositivo: ", 1, 5);
    std::string nome = lerTexto("Nome do dispositivo: ");
    std::string comodo = lerTexto("Cômodo: ");
    std::string marca = lerTexto("Marca: ");
    std::string modelo = lerTexto("Modelo: ");

    if (tipo == 1) {
        int intensidade = lerInteiro(
            "Intensidade inicial (0 a 100): ", 0, 100
        );

        std::cout << "1 - Luz fria | 2 - Luz moderada | 3 - Luz quente\n";
        CorLuz cor = static_cast<CorLuz>(
            lerInteiro("Cor inicial: ", 1, 3)
        );

        dispositivos.push_back(std::make_unique<LuzInteligente>(
            nome, comodo, marca, modelo, intensidade, cor
        ));
    } else if (tipo == 2) {
        std::cout << "1 - Fechada | 2 - Semiaberta | 3 - Aberta\n";
        int estado = lerInteiro("Estado inicial da cortina: ", 1, 3);

        dispositivos.push_back(std::make_unique<CortinaInteligente>(
            nome, comodo, marca, modelo,
            static_cast<EstadoCortina>(estado)
        ));
    } else if (tipo == 3) {
        int bateria = lerInteiro(
            "Nível inicial de bateria (0 a 100): ", 0, 100
        );

        dispositivos.push_back(std::make_unique<RoboAspirador>(
            nome, comodo, marca, modelo, bateria
        ));
    } else if (tipo == 4) {
        std::cout << "1 - Alexa | 2 - Google Assistente | 3 - Siri\n";
        int sistema = lerInteiro("Tipo de assistente: ", 1, 3);
        int volume = lerInteiro("Volume inicial (0 a 100): ", 0, 100);

        dispositivos.push_back(std::make_unique<AssistenteVirtual>(
            nome, comodo, marca, modelo,
            static_cast<TipoAssistente>(sistema), volume
        ));
    } else if (tipo == 5) {
        int temperatura = lerInteiro(
            "Temperatura inicial (16 a 30 °C): ", 16, 30
        );

        dispositivos.push_back(std::make_unique<ArCondicionado>(
            nome, comodo, marca, modelo, temperatura
        ));
    }

    std::cout << "Dispositivo \"" << nome << "\" cadastrado com sucesso!\n";
}

// Lista os dispositivos e seus estados específicos.
void listarDispositivos(
    const std::vector<std::unique_ptr<Dispositivo>>& dispositivos
) {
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

// Solicita a seleção de um dispositivo cadastrado.
int selecionarDispositivo(
    const std::vector<std::unique_ptr<Dispositivo>>& dispositivos
) {
    listarDispositivos(dispositivos);

    int escolha = lerInteiro(
        "Escolha o número do dispositivo: ",
        1,
        static_cast<int>(dispositivos.size())
    );
    return escolha - 1;
}

int main() {
    std::vector<std::unique_ptr<Pessoa>> pessoas;
    std::vector<std::unique_ptr<Dispositivo>> dispositivos;

    std::cout << "------------------------------------------------------------------------\n";
    std::cout << "                       SISTEMA DE CASA INTELIGENTE                      \n";
    std::cout << "------------------------------------------------------------------------\n";
    std::cout << "Cadastro de usuários do sistema. "
                 "O primeiro cadastro deve ser um adulto.\n";

    cadastrarPessoa(pessoas, true);

    while (lerInteiro(
        "\nDeseja cadastrar outra pessoa? (1 - Sim / 0 - Não): ", 0, 1
    ) == 1) {
        cadastrarPessoa(pessoas, false);
    }

    int indiceUsuario = selecionarPessoa(pessoas);
    int opcao = -1;

    // Mantém a interface ativa até que o usuário escolha sair.
    while (opcao != 0) {
        const Pessoa& usuarioAtual = *pessoas[indiceUsuario];

        std::cout << "\n------------------------------------------------------------------------\n";
        std::cout << "Usuário atual: " << usuarioAtual.getNome()
                  << " (" << usuarioAtual.getPrivilegioTexto() << ")\n";
        std::cout << "------------------------------------------------------------------------\n";
        std::cout << "1 - Cadastrar dispositivo\n";
        std::cout << "2 - Listar dispositivos\n";
        std::cout << "3 - Usar dispositivo\n";
        std::cout << "4 - Ligar / Desligar dispositivo\n";
        std::cout << "5 - Recarregar bateria\n";
        std::cout << "6 - Trocar usuário ativo\n";
        std::cout << "7 - Cadastrar nova pessoa\n";
        std::cout << "0 - Sair\n";

        opcao = lerInteiro("Escolha uma opção: ", 0, 7);

        if (opcao == 1) {
            if (usuarioAtual.podeCadastrarDispositivo()) {
                cadastrarDispositivo(dispositivos);
            } else {
                std::cout << "Acesso negado: crianças não podem "
                             "cadastrar dispositivos.\n";
            }
        } else if (opcao == 2) {
            listarDispositivos(dispositivos);
        } else if (opcao == 3) {
            if (dispositivos.empty()) {
                std::cout << "Nenhum dispositivo cadastrado. "
                             "Cadastre um dispositivo primeiro.\n";
            } else {
                dispositivos[selecionarDispositivo(dispositivos)]->usar();
            }
        } else if (opcao == 4) {
            if (dispositivos.empty()) {
                std::cout << "Nenhum dispositivo cadastrado.\n";
            } else {
                Dispositivo& dispositivo =
                    *dispositivos[selecionarDispositivo(dispositivos)];

                // O estado do ar-condicionado também é controlado por aqui,
                // usando ligar/desligar herdados de Dispositivo.
                if (dispositivo.estaLigado()) {
                    dispositivo.desligar();
                } else {
                    dispositivo.ligar();
                }
            }
        } else if (opcao == 5) {
            if (dispositivos.empty()) {
                std::cout << "Nenhum dispositivo cadastrado.\n";
            } else {
                dispositivos[selecionarDispositivo(dispositivos)]->recarregar();
            }
        } else if (opcao == 6) {
            indiceUsuario = selecionarPessoa(pessoas);
        } else if (opcao == 7) {
            if (usuarioAtual.podeCadastrarPessoa()) {
                cadastrarPessoa(pessoas, false);
            } else {
                std::cout << "Acesso negado: apenas Admin pode "
                             "cadastrar novas pessoas.\n";
            }
        } else if (opcao == 0) {
            std::cout << "Encerrando o sistema...\n";
        }
    }

    return 0;
}