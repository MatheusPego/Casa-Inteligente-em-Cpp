# Casa Inteligente em C++

Projeto acadêmico de uma interface em terminal para simular o gerenciamento de dispositivos de uma casa automatizada. O projeto é somente software: estados e ações são simulados pelo programa, sem conexão com dispositivos físicos.

## Funcionalidades

- Pessoa é a classe-base abstrata. Adulto e Crianca herdam os dados de nome e idade.
- A idade determina a categoria: adultos têm 18 anos ou mais; crianças têm menos de 18.
- O primeiro cadastro deve ser de um adulto. Uma criança não pode ser cadastrada se não houver um adulto no sistema.
- Dispositivos compartilham nome, cômodo, marca, modelo e estado ligado/desligado por herança da classe Dispositivo.
- A luz inteligente permite ajustar a intensidade e escolher luz fria, moderada ou quente.
- A cortina inteligente pode ser fechada, semiaberta ou aberta.
- O robô aspirador consome 25 pontos percentuais de bateria por uso. Ao chegar a 0%, informa que precisa ser carregado; a recarga restaura 100%.
- O assistente virtual simula Alexa, Google Assistente ou Siri, incluindo comandos e controle de volume.
- Valores booleanos representam estados como ligado/desligado. Nenhum dispositivo físico é controlado.
