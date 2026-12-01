/*
 * FAZENDA DOS SONHOS - O Segredo da Floresta Encantada
 * Projeto acadêmico em linguagem C
 *
 * Compilação:
 *   gcc fazenda_dos_sonhos.c -o fazenda
 *
 * O programa utiliza:
 * - structs (Animal e Fada)
 * - vetores (animais, fadas e inventário)
 * - matriz bidimensional (plantação 3x3)
 * - passagem por valor (calcularPreco)
 * - passagem por endereço (atualizarMoedas e recuperarEnergia)
 * - funções, condicionais, laços e validação de entradas
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ANIMAIS 20
#define TOTAL_FADAS 4
#define TAM_TERRENO 3
#define TIPOS_PRODUTOS 5

#define TERRENO_VAZIO 0
#define PLANTA_PRONTA 10

typedef struct {
    char nome[30];
    int energia;
    int preco;
    int producao;
    int estoque;
} Animal;

typedef struct {
    char nome[30];
    char habilidade[70];
    int contratada;
    int preco;
} Fada;

/* Vetores e matriz do jogo */
Animal animais[MAX_ANIMAIS];
Fada fadas[TOTAL_FADAS];
int plantacao[TAM_TERRENO][TAM_TERRENO];
int inventario[TIPOS_PRODUTOS] = {0, 0, 0, 0, 0};

const char *nomesPlantas[TIPOS_PRODUTOS] = {
    "Rosa de Cristal",
    "Flor da Lua",
    "Girassol Solar",
    "Cogumelo Encantado",
    "Orquidea Estelar"
};

const int precosSementes[TIPOS_PRODUTOS] = {35, 45, 30, 25, 60};
const int precosProdutos[TIPOS_PRODUTOS] = {50, 65, 40, 35, 90};

int quantidadeAnimais = 0;
int moedas = 500;
int energia = 100;
int cristais = 0;
int nivelFazenda = 1;
int jogoVencido = 0;

/* Prototipos das funcoes */
void inicializarJogo(void);
void mostrarMenu(void);
void consultarFazenda(void);
void comprarAnimal(void);
void cuidarAnimais(void);
void plantarSemente(void);
void regarPlantacao(void);
void colherPlantas(void);
void explorarFloresta(void);
void contratarFada(void);
void consultarFadas(void);
void venderProdutos(void);
void restaurarSantuario(void);
void descansar(void);
void mostrarPlantacao(void);
void atualizarNivel(void);
void atualizarMoedas(int *saldo, int valor);
void recuperarEnergia(int *energiaAtual, int quantidade);
float calcularPreco(float preco, int quantidade);
int lerInteiro(const char *mensagem, int minimo, int maximo);
int fadaContratada(int indice);
void pausar(void);

/* Funcao principal */
int main(void) {
    int opcao;

    srand((unsigned int) time(NULL));
    inicializarJogo();

    printf("\n");
    printf("====================================================\n");
    printf("              FAZENDA DOS SONHOS\n");
    printf("       O Segredo da Floresta Encantada\n");
    printf("====================================================\n");
    printf("Uma antiga magia esta desaparecendo da floresta.\n");
    printf("Cuide da fazenda, ajude as fadas e encontre 3 cristais\n");
    printf("magicos para restaurar o Santuario!\n");

    do {
        mostrarMenu();
        opcao = lerInteiro("Escolha uma opcao: ", 0, 12);

        switch (opcao) {
            case 1:
                consultarFazenda();
                break;
            case 2:
                comprarAnimal();
                break;
            case 3:
                cuidarAnimais();
                break;
            case 4:
                plantarSemente();
                break;
            case 5:
                regarPlantacao();
                break;
            case 6:
                colherPlantas();
                break;
            case 7:
                explorarFloresta();
                break;
            case 8:
                contratarFada();
                break;
            case 9:
                consultarFadas();
                break;
            case 10:
                venderProdutos();
                break;
            case 11:
                restaurarSantuario();
                break;
            case 12:
                descansar();
                break;
            case 0:
                printf("\nVoce saiu da Fazenda dos Sonhos. Ate a proxima!\n");
                break;
            default:
                printf("\nOpcao invalida.\n");
        }

        if (opcao != 0) {
            atualizarNivel();
            pausar();
        }

    } while (opcao != 0 && !jogoVencido);

    if (jogoVencido) {
        printf("\nParabens! Voce salvou a Floresta Encantada!\n");
        printf("Sua Fazenda dos Sonhos agora e uma lenda!\n");
    }

    return 0;
}

/* Prepara os dados iniciais da partida */
void inicializarJogo(void) {
    int i, j;

    strcpy(animais[0].nome, "Unicornio");
    animais[0].energia = 80;
    animais[0].preco = 120;
    animais[0].producao = 2;
    animais[0].estoque = 0;
    quantidadeAnimais = 1;

    strcpy(fadas[0].nome, "Flora");
    strcpy(fadas[0].habilidade, "Aumenta a colheita das plantas");
    fadas[0].contratada = 1;
    fadas[0].preco = 0;

    strcpy(fadas[1].nome, "Lili");
    strcpy(fadas[1].habilidade, "Ajuda a recuperar a energia dos animais");
    fadas[1].contratada = 0;
    fadas[1].preco = 180;

    strcpy(fadas[2].nome, "Estela");
    strcpy(fadas[2].habilidade, "Melhora as recompensas das exploracoes");
    fadas[2].contratada = 0;
    fadas[2].preco = 220;

    strcpy(fadas[3].nome, "Aurora");
    strcpy(fadas[3].habilidade, "Recupera energia depois das exploracoes");
    fadas[3].contratada = 0;
    fadas[3].preco = 200;

    for (i = 0; i < TAM_TERRENO; i++) {
        for (j = 0; j < TAM_TERRENO; j++) {
            plantacao[i][j] = TERRENO_VAZIO;
        }
    }
}

/* Exibe o menu principal */
void mostrarMenu(void) {
    printf("\n\n================ FAZENDA DOS SONHOS ================\n");
    printf("Moedas: %d | Energia: %d | Cristais: %d/3 | Nivel: %d\n",
           moedas, energia, cristais, nivelFazenda);
    printf("=====================================================\n");
    printf("1  - Consultar a fazenda\n");
    printf("2  - Comprar animais magicos\n");
    printf("3  - Cuidar dos animais\n");
    printf("4  - Plantar sementes encantadas\n");
    printf("5  - Regar a plantacao\n");
    printf("6  - Colher plantas\n");
    printf("7  - Explorar a floresta\n");
    printf("8  - Contratar fadas\n");
    printf("9  - Consultar ajudantes fadas\n");
    printf("10 - Vender produtos magicos\n");
    printf("11 - Restaurar o Santuario\n");
    printf("12 - Descansar e recuperar energia (15 moedas)\n");
    printf("0  - Sair\n");
    printf("=====================================================\n");
}

/* Consulta os recursos e mostra o terreno */
void consultarFazenda(void) {
    int i;

    printf("\n----------- SITUACAO DA FAZENDA -----------\n");
    printf("Moedas magicas: %d\n", moedas);
    printf("Energia: %d/100\n", energia);
    printf("Cristais encontrados: %d de 3\n", cristais);
    printf("Animais na fazenda: %d\n", quantidadeAnimais);

    printf("\nAnimais:\n");
    for (i = 0; i < quantidadeAnimais; i++) {
        printf("%d. %s | Energia: %d | Produtos guardados: %d\n",
               i + 1, animais[i].nome, animais[i].energia,
               animais[i].estoque);
    }

    printf("\nPlantacao:\n");
    mostrarPlantacao();
    printf("-------------------------------------------\n");
}

/* Mostra a matriz e o estado de cada terreno */
void mostrarPlantacao(void) {
    int i, j, codigo;

    printf("      1   2   3\n");
    for (i = 0; i < TAM_TERRENO; i++) {
        printf(" %d   ", i + 1);
        for (j = 0; j < TAM_TERRENO; j++) {
            codigo = plantacao[i][j];

            if (codigo == TERRENO_VAZIO) {
                printf("[ ] ");
            } else if (codigo >= PLANTA_PRONTA + 1 &&
                       codigo <= PLANTA_PRONTA + TIPOS_PRODUTOS) {
                printf("[P] ");
            } else {
                printf("[S] ");
            }
        }
        printf("\n");
    }
    printf("[ ] vazio | [S] semente plantada | [P] pronta para colher\n");
}

/* Compra um animal e cadastra no vetor */
void comprarAnimal(void) {
    int opcao, preco;
    Animal novo;

    if (quantidadeAnimais >= MAX_ANIMAIS) {
        printf("\nA fazenda ja atingiu o limite de animais.\n");
        return;
    }

    printf("\n----------- LOJA DE ANIMAIS MAGICOS -----------\n");
    printf("1 - Ovelha das Nuvens (100 moedas)\n");
    printf("2 - Dragao Dourado (250 moedas)\n");
    printf("3 - Coelho Lunar (90 moedas)\n");
    printf("4 - Pegaso (200 moedas)\n");
    printf("5 - Fenix (300 moedas)\n");
    printf("0 - Voltar\n");

    opcao = lerInteiro("Qual animal deseja comprar? ", 0, 5);
    if (opcao == 0) return;

    switch (opcao) {
        case 1:
            strcpy(novo.nome, "Ovelha das Nuvens");
            preco = 100;
            novo.producao = 2;
            break;
        case 2:
            strcpy(novo.nome, "Dragao Dourado");
            preco = 250;
            novo.producao = 4;
            break;
        case 3:
            strcpy(novo.nome, "Coelho Lunar");
            preco = 90;
            novo.producao = 2;
            break;
        case 4:
            strcpy(novo.nome, "Pegaso");
            preco = 200;
            novo.producao = 3;
            break;
        default:
            strcpy(novo.nome, "Fenix");
            preco = 300;
            novo.producao = 5;
            break;
    }

    if (moedas < preco) {
        printf("\nVoce nao tem moedas suficientes para essa compra.\n");
        return;
    }

    atualizarMoedas(&moedas, -preco);
    novo.energia = 100;
    novo.preco = preco;
    novo.estoque = 0;
    animais[quantidadeAnimais] = novo;
    quantidadeAnimais++;

    printf("\n%s agora faz parte da sua fazenda! Que alegria!\n", novo.nome);
}

/* Recupera energia dos animais e gera produtos */
void cuidarAnimais(void) {
    int i, recuperacao = 20;

    if (fadaContratada(1)) {
        recuperacao += 10;
        printf("\nLili esta ajudando a cuidar dos animais!\n");
    }

    printf("\n----------- CUIDADO DOS ANIMAIS -----------\n");
    for (i = 0; i < quantidadeAnimais; i++) {
        if (animais[i].energia < 100) {
            recuperarEnergia(&animais[i].energia, recuperacao);
        }

        if (animais[i].energia >= 20) {
            animais[i].estoque += animais[i].producao;
            animais[i].energia -= 10;
            printf("%s foi cuidado e produziu %d unidades.\n",
                   animais[i].nome, animais[i].producao);
        } else {
            printf("%s esta cansado e precisa descansar.\n",
                   animais[i].nome);
        }
    }
}

/* Planta uma semente em uma posicao livre da matriz */
void plantarSemente(void) {
    int tipo, linha, coluna;

    printf("\n----------- SEMENTES ENCANTADAS -----------\n");
    for (tipo = 0; tipo < TIPOS_PRODUTOS; tipo++) {
        printf("%d - %s (%d moedas)\n", tipo + 1,
               nomesPlantas[tipo], precosSementes[tipo]);
    }

    tipo = lerInteiro("Escolha a semente (1 a 5): ", 1, 5) - 1;
    linha = lerInteiro("Escolha a linha do terreno (1 a 3): ", 1, 3) - 1;
    coluna = lerInteiro("Escolha a coluna do terreno (1 a 3): ", 1, 3) - 1;

    if (plantacao[linha][coluna] != TERRENO_VAZIO) {
        printf("\nEsse espaco ja esta ocupado. Escolha outro terreno.\n");
        return;
    }

    if (moedas < precosSementes[tipo]) {
        printf("\nVoce nao tem moedas suficientes para comprar essa semente.\n");
        return;
    }

    atualizarMoedas(&moedas, -precosSementes[tipo]);
    plantacao[linha][coluna] = tipo + 1;
    printf("\n%s foi plantada com sucesso!\n", nomesPlantas[tipo]);

    if (fadaContratada(0)) {
        printf("Flora abencoou sua plantacao. As sementes estao protegidas!\n");
    }
}

/* Regar transforma a semente plantada em planta pronta */
void regarPlantacao(void) {
    int linha, coluna, codigo;

    mostrarPlantacao();
    linha = lerInteiro("Linha para regar (1 a 3): ", 1, 3) - 1;
    coluna = lerInteiro("Coluna para regar (1 a 3): ", 1, 3) - 1;

    codigo = plantacao[linha][coluna];

    if (codigo == TERRENO_VAZIO) {
        printf("\nNao existe nenhuma semente nesse espaco.\n");
        return;
    }

    if (codigo >= PLANTA_PRONTA + 1) {
        printf("\nEssa planta ja esta pronta para ser colhida!\n");
        return;
    }

    if (energia < 5) {
        printf("\nEnergia insuficiente para regar. Explore ou descanse.\n");
        return;
    }

    energia -= 5;
    plantacao[linha][coluna] = codigo + PLANTA_PRONTA;
    printf("\nA plantinha recebeu agua e cresceu magicamente!\n");
}

/* Colhe uma planta pronta e adiciona ao inventario */
void colherPlantas(void) {
    int linha, coluna, codigo, tipo, quantidade = 1;

    mostrarPlantacao();
    linha = lerInteiro("Linha para colher (1 a 3): ", 1, 3) - 1;
    coluna = lerInteiro("Coluna para colher (1 a 3): ", 1, 3) - 1;

    codigo = plantacao[linha][coluna];

    if (codigo == TERRENO_VAZIO) {
        printf("\nEsse terreno esta vazio.\n");
        return;
    }

    if (codigo <= PLANTA_PRONTA) {
        printf("\nA planta ainda precisa ser regada antes da colheita.\n");
        return;
    }

    tipo = codigo - PLANTA_PRONTA - 1;

    if (fadaContratada(0)) {
        quantidade++;
        printf("\nFlora usou sua magia: voce recebeu uma unidade extra!\n");
    }

    inventario[tipo] += quantidade;
    plantacao[linha][coluna] = TERRENO_VAZIO;

    printf("\nVoce colheu %d unidade(s) de %s!\n",
           quantidade, nomesPlantas[tipo]);
}

/* Explora a floresta e encontra recompensas aleatorias */
void explorarFloresta(void) {
    int resultado, recompensa;

    if (energia < 20) {
        printf("\nVoce precisa de pelo menos 20 pontos de energia para explorar.\n");
        return;
    }

    energia -= 20;
    printf("\nVoce entrou na Floresta dos Misterios...\n");

    resultado = rand() % 4;

    switch (resultado) {
        case 0:
            if (cristais < 3) {
                cristais++;
                printf("Que sorte! Voce encontrou um cristal magico!\n");
            } else {
                printf("Voce encontrou um cristal, mas ja possui os tres necessarios.\n");
                atualizarMoedas(&moedas, 50);
            }
            break;
        case 1:
            recompensa = 40;
            if (fadaContratada(2)) {
                recompensa += 20;
                printf("Estela encontrou moedas extras para voce!\n");
            }
            atualizarMoedas(&moedas, recompensa);
            printf("Voce encontrou %d moedas escondidas!\n", recompensa);
            break;
        case 2:
            printf("Voce encontrou uma criatura magica precisando de ajuda.\n");
            recuperarEnergia(&energia, 15);
            printf("Ao ajuda-la, voce recebeu 15 pontos de energia!\n");
            break;
        default:
            printf("A floresta estava tranquila. Voce encontrou flores raras!\n");
            inventario[4]++;
            break;
    }

    if (fadaContratada(3)) {
        recuperarEnergia(&energia, 10);
        printf("Aurora recuperou 10 pontos de energia!\n");
    }
}

/* Contrata uma das fadas disponiveis */
void contratarFada(void) {
    int opcao;

    printf("\n----------- CONTRATAR FADAS -----------\n");
    printf("1 - Lili (180 moedas) - Ajuda os animais\n");
    printf("2 - Estela (220 moedas) - Melhora exploracoes\n");
    printf("3 - Aurora (200 moedas) - Recupera energia\n");
    printf("0 - Voltar\n");

    opcao = lerInteiro("Qual fada deseja contratar? ", 0, 3);
    if (opcao == 0) return;

    if (fadas[opcao].contratada) {
        printf("\nEssa fada ja trabalha na sua fazenda!\n");
        return;
    }

    if (moedas < fadas[opcao].preco) {
        printf("\nVoce nao tem moedas suficientes.\n");
        return;
    }

    atualizarMoedas(&moedas, -fadas[opcao].preco);
    fadas[opcao].contratada = 1;
    printf("\n%s agora e sua ajudante! %s.\n",
           fadas[opcao].nome, fadas[opcao].habilidade);
}

/* Lista todas as fadas e suas habilidades */
void consultarFadas(void) {
    int i;

    printf("\n----------- SUAS FADAS -----------\n");
    for (i = 0; i < TOTAL_FADAS; i++) {
        printf("%s - %s\n", fadas[i].nome, fadas[i].habilidade);
        if (fadas[i].contratada) {
            printf("Status: Contratada\n\n");
        } else {
            printf("Status: Ainda nao contratada | Preco: %d moedas\n\n",
                   fadas[i].preco);
        }
    }
}

/* Vende todos os produtos que estao guardados */
void venderProdutos(void) {
    int i, total = 0, quantidadeTotal = 0;
    float valor;

    printf("\n----------- VENDA DE PRODUTOS -----------\n");

    for (i = 0; i < quantidadeAnimais; i++) {
        if (animais[i].estoque > 0) {
            valor = calcularPreco(25.0f, animais[i].estoque);
            total += (int) valor;
            quantidadeTotal += animais[i].estoque;
            printf("%s: %d unidades\n",
                   animais[i].nome, animais[i].estoque);
            animais[i].estoque = 0;
        }
    }

    for (i = 0; i < TIPOS_PRODUTOS; i++) {
        if (inventario[i] > 0) {
            valor = calcularPreco((float) precosProdutos[i], inventario[i]);
            total += (int) valor;
            quantidadeTotal += inventario[i];
            printf("%s: %d unidade(s)\n",
                   nomesPlantas[i], inventario[i]);
            inventario[i] = 0;
        }
    }

    if (quantidadeTotal == 0) {
        printf("Voce ainda nao possui produtos para vender.\n");
        return;
    }

    atualizarMoedas(&moedas, total);
    printf("\nVenda realizada! Voce recebeu %d moedas magicas.\n", total);
}

/* Usa os tres cristais para completar a missao */
void descansar(void) {
    int recuperacao = 35;

    if (energia >= 100) {
        printf("\nSua energia ja esta completa! Voce nao precisa descansar.\n");
        return;
    }

    if (moedas < 15) {
        printf("\nVoce precisa de 15 moedas para descansar na pousada magica.\n");
        return;
    }

    atualizarMoedas(&moedas, -15);
    recuperarEnergia(&energia, recuperacao);

    printf("\nVoce descansou na pousada magica.\n");
    printf("Pagou 15 moedas e recuperou ate 35 pontos de energia.\n");
    printf("Energia atual: %d/100\n", energia);
}

void restaurarSantuario(void) {
    if (cristais < 3) {
        printf("\nVoce ainda precisa encontrar %d cristal(is).\n",
               3 - cristais);
        return;
    }

    printf("\nOs tres cristais foram colocados no Santuario...\n");
    printf("Uma luz verde atravessa toda a floresta!\n");
    printf("As plantas florescem e os animais recuperam sua magia.\n");
    jogoVencido = 1;
}

/* Atualiza o nivel de acordo com o progresso */
void atualizarNivel(void) {
    int novoNivel = 1;

    if (quantidadeAnimais >= 3) novoNivel = 2;
    if (quantidadeAnimais >= 5 && cristais >= 1) novoNivel = 3;
    if (cristais >= 2) novoNivel = 4;
    if (cristais >= 3) novoNivel = 5;

    if (novoNivel > nivelFazenda) {
        nivelFazenda = novoNivel;
        printf("\n*** Parabens! Sua fazenda avancou para o nivel %d! ***\n",
               nivelFazenda);
    }

    if (cristais >= 3 && !jogoVencido) {
        printf("\nVoce ja encontrou os tres cristais!\n");
        printf("Agora escolha a opcao 11 no menu para restaurar o Santuario.\n");
    }
}

/* Passagem por endereco: altera o saldo original */
void atualizarMoedas(int *saldo, int valor) {
    *saldo += valor;
    if (*saldo < 0) {
        *saldo = 0;
    }
}

/* Passagem por endereco: recupera energia sem ultrapassar 100 */
void recuperarEnergia(int *energiaAtual, int quantidade) {
    *energiaAtual += quantidade;
    if (*energiaAtual > 100) {
        *energiaAtual = 100;
    }
}

/* Passagem por valor: calcula o valor sem alterar os argumentos */
float calcularPreco(float preco, int quantidade) {
    return preco * quantidade;
}

/* Le e valida numeros digitados pelo usuario */
int lerInteiro(const char *mensagem, int minimo, int maximo) {
    char entrada[100];
    char *fim;
    long valor;

    while (1) {
        printf("%s", mensagem);

        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            printf("\nEntrada encerrada. Encerrando o jogo.\n");
            exit(0);
        }

        valor = strtol(entrada, &fim, 10);

        while (*fim == ' ' || *fim == '\t' || *fim == '\n' || *fim == '\r') {
            fim++;
        }

        if (fim == entrada || *fim != '\0') {
            printf("Digite apenas um numero inteiro.\n");
            continue;
        }

        if (valor < minimo || valor > maximo) {
            printf("Escolha um valor entre %d e %d.\n", minimo, maximo);
            continue;
        }

        return (int) valor;
    }
}

/* Verifica se determinada fada ja foi contratada */
int fadaContratada(int indice) {
    if (indice < 0 || indice >= TOTAL_FADAS) {
        return 0;
    }
    return fadas[indice].contratada;
}

/* Aguarda o usuario antes de voltar ao menu */
void pausar(void) {
    char entrada[10];
    printf("\nPressione ENTER para voltar ao menu...");
    fgets(entrada, sizeof(entrada), stdin);
}
