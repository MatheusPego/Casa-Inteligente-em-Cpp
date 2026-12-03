#include "Pessoa.hpp"
#include "Smartphone.hpp"

int main() {
    // Teste para a classe Pessoa
    Pessoa usuario("Carlos");
    usuario.apresentar();
    
    // Teste para a classe Smartphone 
    Smartphone meuCelular("Apple", "Iphone XR", "Celular do Carlos ");
    
    meuCelular.exibirInfo();
    meuCelular.ligar();
    meuCelular.desligar();

    return 0;
}