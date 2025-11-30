#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Constantes ---
#define NOME_SALA_MAX 50

// --- Estrutura do Nó da Árvore (Cômodo/Sala) ---
typedef struct Sala {
    char nome[NOME_SALA_MAX];
    struct Sala *esquerda; // Ponteiro para o cômodo à esquerda
    struct Sala *direita;  // Ponteiro para o cômodo à direita
} Sala;

// --- PROTÓTIPOS DE FUNÇÕES ---
Sala* criarSala(const char *nome);
void montarMapa(Sala **raiz);
void explorarSalas(Sala *atual);
void limparBuffer();

// --- FUNÇÃO PRINCIPAL ---
int main() {
    // A raiz da árvore, representando o Hall de Entrada.
    Sala *hallEntrada = NULL; 
    
    printf("🕵️‍♂️ Bem-vindo a Detective Quest - Mapa da Mansao 🕵️‍♀️\n");
    printf("==================================================\n");

    // Monta a estrutura da árvore binária da mansão
    montarMapa(&hallEntrada); 

    if (hallEntrada != NULL) {
        printf("Mapa carregado com sucesso. Iniciando exploracao...\n");
        // Inicia a exploração a partir da raiz (Hall de Entrada)
        explorarSalas(hallEntrada); 
    } else {
        printf("Erro: Nao foi possivel montar o mapa da mansao.\n");
    }

    // Nota: Em um programa mais completo, liberaríamos a memória alocada (free) aqui.

    return 0;
}

// ====================================================================
// === FUNÇÕES DE INFRAESTRUTURA ===
// ====================================================================

/**
 * @brief Limpa o buffer de entrada do teclado.
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Cria dinamicamente um novo cômodo (nó da árvore) com o nome especificado.
 * @param nome O nome do cômodo.
 * @return Um ponteiro para a nova Sala criada ou NULL em caso de falha.
 */
Sala* criarSala(const char *nome) {
    // Alocação dinâmica de memória para a nova struct Sala
    Sala *novaSala = (Sala*)malloc(sizeof(Sala));
    
    if (novaSala == NULL) {
        perror("Erro ao alocar memoria para a sala.");
        return NULL;
    }
    
    // Inicializa o nome
    strncpy(novaSala->nome, nome, NOME_SALA_MAX - 1);
    novaSala->nome[NOME_SALA_MAX - 1] = '\0';
    
    // Inicializa os ponteiros dos filhos como NULL (sem caminhos inicialmente)
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    return novaSala;
}

/**
 * @brief Monta a estrutura predefinida do mapa da mansão (Árvore Binária).
 * @param raiz Ponteiro para o ponteiro da Sala Raiz (Hall de Entrada).
 */
void montarMapa(Sala **raiz) {
    // Nível 0 (Raiz)
    *raiz = criarSala("Hall de Entrada");

    // Nível 1
    Sala *salaEstar = criarSala("Sala de Estar");
    Sala *cozinha = criarSala("Cozinha");
    (*raiz)->esquerda = salaEstar;
    (*raiz)->direita = cozinha;

    // Nível 2
    Sala *biblioteca = criarSala("Biblioteca");
    Sala *jantar = criarSala("Sala de Jantar");
    Sala *lavanderia = criarSala("Lavanderia");
    Sala *jardim = criarSala("Jardim");
    
    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jantar;

    cozinha->esquerda = lavanderia;
    cozinha->direita = jardim;

    // Nível 3 (Nós Folha - Fim do Caminho)
    // Deixamos os filhos destas salas como NULL para serem as 'folhas'
    Sala *escritorio = criarSala("Escritorio");
    Sala *quartoMestre = criarSala("Quarto Mestre"); 
    
    biblioteca->esquerda = escritorio; // Folha 1: Escritório (Caminho final)
    biblioteca->direita = NULL;       // Caminho bloqueado ou sem saída
    
    jantar->esquerda = NULL;
    jantar->direita = quartoMestre;   // Folha 2: Quarto Mestre (Caminho final)
    
    lavanderia->esquerda = NULL;
    lavanderia->direita = NULL;       // Folha 3: Lavanderia (Caminho final)
    
    jardim->esquerda = NULL;
    jardim->direita = NULL;           // Folha 4: Jardim (Caminho final)
    
    escritorio->esquerda = NULL;
    escritorio->direita = NULL;
    
    quartoMestre->esquerda = NULL;
    quartoMestre->direita = NULL;

    printf("Mapa da Mansao montado com %d niveis.\n", 4);
}

// ====================================================================
// === FUNÇÃO DE EXPLORAÇÃO INTERATIVA ===
// ====================================================================

/**
 * @brief Permite ao jogador navegar interativamente pela árvore binária.
 * @param atual O cômodo (nó) onde o jogador está atualmente.
 */
void explorarSalas(Sala *atual) {
    char escolha;
    
    printf("\n--> Voce esta no(a): **%s**\n", atual->nome);

    // Verifica se o cômodo atual é um nó-folha (não tem mais caminhos)
    if (atual->esquerda == NULL && atual->direita == NULL) {
        printf("🚪 Caminho sem saida! Esta sala nao tem mais portas. Fim da exploracao.\n");
        return;
    }

    do {
        printf("\nOpcoes de Caminho:\n");
        
        if (atual->esquerda != NULL) {
            printf(" [e] Esquerda: Ir para **%s**\n", atual->esquerda->nome);
        }
        if (atual->direita != NULL) {
            printf(" [d] Direita: Ir para **%s**\n", atual->direita->nome);
        }
        printf(" [s] Sair: Encerrar a busca\n");
        printf("Escolha: ");
        
        // Lê a escolha do jogador
        if (scanf(" %c", &escolha) != 1) { // Espaço antes de %c ignora whitespaces
            escolha = ' '; 
            limparBuffer();
            continue;
        }
        limparBuffer();

        if (escolha == 'e' || escolha == 'E') {
            if (atual->esquerda != NULL) {
                // Chama recursivamente a função para continuar a exploração à esquerda
                explorarSalas(atual->esquerda);
                return; // Retorna após a exploração do sub-mapa
            } else {
                printf("⚠️ Nao ha caminho valido para a Esquerda. Tente outra direcao.\n");
            }
        } 
        else if (escolha == 'd' || escolha == 'D') {
            if (atual->direita != NULL) {
                // Chama recursivamente a função para continuar a exploração à direita
                explorarSalas(atual->direita);
                return; // Retorna após a exploração do sub-mapa
            } else {
                printf("⚠️ Nao ha caminho valido para a Direita. Tente outra direcao.\n");
            }
        } 
        else if (escolha == 's' || escolha == 'S') {
            printf("🛑 Exploracao encerrada pelo jogador na sala: %s.\n", atual->nome);
            return;
        } 
        else {
            printf("Opcao invalida. Digite 'e', 'd' ou 's'.\n");
        }
        
    } while (1); // Loop continua até que um caminho válido seja escolhido ou o jogador saia.
}