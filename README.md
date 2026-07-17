# Simulador de Ligação Química: Molécula de Água [H_2O]

Este projeto é uma implementação em **C** que resolve o clássico problema de concorrência e sincronização da molécula de água, originalmente proposto no livro **The Little Book of Semaphores** por Allen B. Downey.

A aplicação simula threads de Hidrogênio [**H**] e Oxigênio [**O**] chegando de forma assíncrona. O objetivo é criar uma barreira estrita onde elas só podem passar em grupos exatos de 3 átomos (2 de Hidrogênio e 1 de Oxigênio) para formar a molécula [**H_2O**].

O código é subdividido em 4 arquivos diferentes:

- **/water.h**: Cabeçalho do programa, onde são declaradas as variáveis globais, e expõe as assinaturas das funções.
- **/water.c**: Núcleo do programa, onde são definidas as variáveis globais de fato, e a função main, responsável por gerenciar o ciclo de vida das threads, assim como coordenar a visualização gráfica via stdout.
- **/oxygen.c**: Contém o comportamento das threads de Oxigênio.
- **/hydrogen.c**: Contém o comportamento das threads de Hidrogênio.

A sincronização é dificultada, neste tipo de problema, pelas **condições de corrida** (duas threads alterando contadores simultâneamente) e por **impasses** (deadlocks, starvation). Para evitá-los, foram-se empregados os seguintes mecanismos:

- **Exclusão Mútua**: Toda vez que qualquer thread chega, ela imediatamente dá um lock no mutex global. Isso viabiliza a atualização das variáveis de contagem de modo seguro e atômico.
- **Espera do Oxigênio**: Sempre que uma thread de Oxigênio chega, ela incrementa seu contador e entra em um loop de checagem. Enquanto não houver pelo menos 2 Hidrogênios também na fila, ela abre mão do mutex e dorme.
- **Gatilho do Hidrogênio**: Quando uma thread de Hidrogênio chega, ela verifica se a condição para a ligação é válida e, se for, envia um sinal para acordar o Oxigênio.
- **Barreira de Liberação Exclusiva**: O Oxigênio acordado assume o controle e decrementa os contadores e dispara sinais para dois Hidrogênios específicos.

A reação então é simulada pela função "bond" que tem a garantia de sempre receber 1 Oxigênio e 2 Hidrogênios. Logo após estes 3 saem com segurança e liberam o mutex para o próximo grupo de átomos.
