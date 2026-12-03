#ifndef ENTRADA_HPP
#define ENTRADA_HPP

#include <iostream>
#include <limits>
#include <string>

inline int lerInteiro(const std::string& mensagem, int min, int max) {
    int valor;
    while (true) {
        std::cout << mensagem;
        if (std::cin >> valor && valor >= min && valor <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valor;
        }
        std::cout << "Valor inválido. Digite um número entre " << min << " e " << max << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

inline std::string lerTexto(const std::string& mensagem) {
    std::string texto;
    while (true) {
        std::cout << mensagem;
        std::getline(std::cin, texto);
        if (!texto.empty()) {
            return texto;
        }
        std::cout << "O texto não pode ficar vazio.\n";
    }
}

#endif // ENTRADA_HPP