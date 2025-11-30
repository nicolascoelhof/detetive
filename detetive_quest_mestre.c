#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Constantes ---
#define NOME_SALA_MAX 50
#define PISTA_MAX 100
#define SUSPEITO_MAX 50
#define HASH_SIZE 10 // Tamanho da Tabela Hash

// ====================================================================
// --- ESTRUTURA 1: MAPA DA MANSÃO (Árvore Binária) ---
// ====================================================================
typedef struct Sala {
    char nome[NOME_SALA_MAX];
    char pista[PISTA_MAX]; // Pista estática associada ao cômodo
    struct Sala *esquerda;  // Caminho à esquerda
    struct Sala *direita;   // Caminho à direita
} Sala;

// ====================================================================
// --- ESTRUTURA 2: PISTAS COLETADAS (Árvore Binária de Busca - BST) ---
// ====================================================================
typedef struct PistaNode {
    char conteudo[PISTA_MAX];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

// ====================================================================
// --- ESTRUTURA 3: ASSOCIAÇÃO PISTA/SUSPEITO (Tabela Hash) ---
// ====================================================================

// Nó para o encadeamento separado na Hash (Separate Chaining)
typedef struct HashEntry {
    char pista[PISTA_MAX];
    char suspeito[SUSPEITO_MAX];
    struct HashEntry *proximo;
} HashEntry;

// Tabela Hash (array de ponteiros para HashEntry)
typedef struct HashTable {
    HashEntry *tabela[HASH_SIZE];
} HashTable;

// --- PROTÓTIPOS DE FUNÇÕES ---
// Auxiliares
void limparBuffer();
char* encontrarSuspeitoEstatico(const char *pista);

// Mapa da Mansão (AB)
Sala* criarSala(const char *nome, const char *pista);
void montarMapa(Sala **raiz);

// Árvore de Pistas (BST)
PistaNode* criarPistaNode(const char *conteudo);
PistaNode* inserirPista(PistaNode *raiz, const char *conteudo);
void exibirPistas(PistaNode *raiz);

// Tabela Hash
void inicializarHash(HashTable *tabela);
unsigned int hashFunction(const char *str);
void inserirNaHash(HashTable *tabela, const char *pista, const char *suspeito);
int verificarSuspeitoFinal(const char *acusado, HashTable *tabela, PistaNode *coletadas);

// Exploração
void explorarSalas(Sala *atual, PistaNode **pistasColetadas, HashTable *tabelaHash);

// ====================================================================
// === FUNÇÃO PRINCIPAL ===
// ====================================================================
int main() {
    Sala *hallEntrada = NULL;          // Raiz da Árvore do Mapa
    PistaNode *pistasColetadas = NULL; // Raiz da BST de Pistas
    HashTable tabelaHash;              // Tabela Hash para Suspeitos

    printf("🕵️‍♂️ Detective Quest: Nivel Mestre (AB + BST + Hash) 🕵️‍♀️\n");
    printf("==============================================================\n");

    // Inicializa a Tabela Hash
    inicializarHash(&tabelaHash);
    
    // Monta o Mapa da Mansão (Árvore Binária)
    montarMapa(&hallEntrada); 
    
    // Inserção estática de todas as pistas no Hash
    // Note: Em um projeto real, isso seria populado dinamicamente ou de um arquivo.
    inserirNaHash(&tabelaHash, "Uma luva de seda foi deixada no chao.", "Madame Celeste");
    inserirNaHash(&tabelaHash, "Um bilhete rasgado menciona um encontro secreto.", "Professor Plum");
    inserirNaHash(&tabelaHash, "O livro 'Crime e Castigo' tem a pagina 42 marcada.", "Madame Celeste");
    inserirNaHash(&tabelaHash, "A faca favorita do chefe desapareceu.", "Chef Pierre");
    inserirNaHash(&tabelaHash, "Um charuto cubano recem-fumado esta no cinzeiro.", "Professor Plum");
    
    if (hallEntrada != NULL) {
        printf("Mapa carregado. Iniciando exploracao a partir do Hall de Entrada.\n");
        
        // Inicia a exploração interativa, coletando e inserindo pistas na BST e na Hash
        explorarSalas(hallEntrada, &pistasColetadas, &tabelaHash);
        
        printf("\n==============================================================\n");
        printf("  FIM DA EXPLORACAO\n");
        printf("==============================================================\n");

        // FASE DE JULGAMENTO
        verificarSuspeitoFinal("Vazio", &tabelaHash, pistasColetadas);
        
    } else {
        printf("Erro: Nao foi possivel montar o mapa da mansao.\n");
    }

    return 0;
}

// ====================================================================
// === FUNÇÕES AUXILIARES E GERAIS ===
// ====================================================================

/**
 * @brief Limpa o buffer de entrada do teclado.
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ====================================================================
// === FUNÇÕES DO MAPA DA MANSÃO (Árvore Binária) ===
// ====================================================================

/**
 * @brief Cria dinamicamente um novo cômodo (nó da árvore) com o nome e pista.
 * @param nome O nome do cômodo.
 * @param pista O conteúdo da pista (pode ser vazio).
 * @return Um ponteiro para a nova Sala criada.
 */
Sala* criarSala(const char *nome, const char *pista) {
    Sala *novaSala = (Sala*)malloc(sizeof(Sala));
    
    if (novaSala == NULL) {
        perror("Erro ao alocar memoria para a sala.");
        return NULL;
    }
    
    strncpy(novaSala->nome, nome, NOME_SALA_MAX - 1);
    novaSala->nome[NOME_SALA_MAX - 1] = '\0';
    
    strncpy(novaSala->pista, pista, PISTA_MAX - 1);
    novaSala->pista[PISTA_MAX - 1] = '\0';
    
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
    *raiz = criarSala("Hall de Entrada", "Uma luva de seda foi deixada no chao.");

    // Nível 1
    Sala *salaEstar = criarSala("Sala de Estar", "Um bilhete rasgado menciona um encontro secreto.");
    Sala *cozinha = criarSala("Cozinha", "A faca favorita do chefe desapareceu.");
    (*raiz)->esquerda = salaEstar;
    (*raiz)->direita = cozinha;

    // Nível 2
    Sala *biblioteca = criarSala("Biblioteca", "O livro 'Crime e Castigo' tem a pagina 42 marcada.");
    Sala *jantar = criarSala("Sala de Jantar", "Nenhuma pista.");
    Sala *lavanderia = criarSala("Lavanderia", "Nenhuma pista.");
    Sala *jardim = criarSala("Jardim", "Nenhuma pista.");
    
    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jantar;

    cozinha->esquerda = lavanderia;
    cozinha->direita = jardim;

    // Nível 3 
    Sala *escritorio = criarSala("Escritorio", "Um charuto cubano recem-fumado esta no cinzeiro.");
    Sala *quartoMestre = criarSala("Quarto Mestre", "Nenhuma pista."); 
    
    biblioteca->esquerda = escritorio; 
    biblioteca->direita = NULL;       
    
    jantar->esquerda = NULL;
    jantar->direita = quartoMestre;   
    
    lavanderia->esquerda = NULL;
    lavanderia->direita = NULL;       
    
    jardim->esquerda = NULL;
    jardim->direita = NULL;           
    
    escritorio->esquerda = NULL;
    escritorio->direita = NULL;
    
    quartoMestre->esquerda = NULL;
    quartoMestre->direita = NULL;
}

// ====================================================================
// === FUNÇÕES DA ÁRVORE DE PISTAS (BST) ===
// ====================================================================

/**
 * @brief Cria dinamicamente um novo nó para a BST de pistas.
 * @param conteudo O texto da pista.
 * @return Um ponteiro para a nova PistaNode.
 */
PistaNode* criarPistaNode(const char *conteudo) {
    PistaNode *novoNo = (PistaNode*)malloc(sizeof(PistaNode));
    if (novoNo == NULL) {
        perror("Erro ao alocar memoria para a pista.");
        return NULL;
    }
    strncpy(novoNo->conteudo, conteudo, PISTA_MAX - 1);
    novoNo->conteudo[PISTA_MAX - 1] = '\0';
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    return novoNo;
}

/**
 * @brief Insere uma nova pista na Árvore Binária de Busca (BST) de forma recursiva.
 * @param raiz A raiz da BST.
 * @param conteudo O texto da pista a ser inserida.
 * @return A nova raiz da BST.
 */
PistaNode* inserirPista(PistaNode *raiz, const char *conteudo) {
    if (raiz == NULL) {
        return criarPistaNode(conteudo);
    }
    // strcasecmp ignora maiúsculas/minúsculas para ordenação
    int comparacao = strcasecmp(conteudo, raiz->conteudo); 
    
    if (comparacao < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, conteudo);
    } else if (comparacao > 0) {
        raiz->direita = inserirPista(raiz->direita, conteudo);
    } 
    return raiz;
}

/**
 * @brief Exibe todas as pistas da BST em ordem alfabética (Percurso In-ordem).
 * @param raiz A raiz da BST.
 */
void exibirPistas(PistaNode *raiz) {
    if (raiz != NULL) {
        exibirPistas(raiz->esquerda);
        printf("- %s\n", raiz->conteudo);
        exibirPistas(raiz->direita);
    }
}

// ====================================================================
// === FUNÇÕES DA TABELA HASH (Suspeitos) ===
// ====================================================================

/**
 * @brief Inicializa todos os ponteiros da tabela hash para NULL.
 * @param tabela Ponteiro para a HashTable.
 */
void inicializarHash(HashTable *tabela) {
    for (int i = 0; i < HASH_SIZE; i++) {
        tabela->tabela[i] = NULL;
    }
}

/**
 * @brief Função hash simples (soma dos valores ASCII dos caracteres).
 * @param str A string (pista) a ser hasheada.
 * @return O índice hash.
 */
unsigned int hashFunction(const char *str) {
    unsigned int hash = 0;
    while (*str) {
        hash += *str++;
    }
    return hash % HASH_SIZE;
}

/**
 * @brief Insere a associação pista/suspeito na tabela hash.
 * @param tabela Ponteiro para a HashTable.
 * @param pista O texto da pista (chave).
 * @param suspeito O nome do suspeito (valor).
 */
void inserirNaHash(HashTable *tabela, const char *pista, const char *suspeito) {
    unsigned int index = hashFunction(pista);
    
    // Aloca novo nó (entry)
    HashEntry *novaEntry = (HashEntry*)malloc(sizeof(HashEntry));
    if (novaEntry == NULL) {
        perror("Erro ao alocar memoria para HashEntry.");
        return;
    }

    // Copia os dados
    strncpy(novaEntry->pista, pista, PISTA_MAX - 1);
    novaEntry->pista[PISTA_MAX - 1] = '\0';
    strncpy(novaEntry->suspeito, suspeito, SUSPEITO_MAX - 1);
    novaEntry->suspeito[SUSPEITO_MAX - 1] = '\0';

    // Insere no início do encadeamento
    novaEntry->proximo = tabela->tabela[index];
    tabela->tabela[index] = novaEntry;
}

/**
 * @brief Consulta o suspeito correspondente a uma pista na tabela hash.
 * @param tabela Ponteiro para a HashTable.
 * @param pista O texto da pista.
 * @return O nome do suspeito ou "Desconhecido" se não for encontrado.
 */
char* encontrarSuspeito(HashTable *tabela, const char *pista) {
    unsigned int index = hashFunction(pista);
    HashEntry *atual = tabela->tabela[index];

    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0) {
            return atual->suspeito; // Suspeito encontrado
        }
        atual = atual->proximo;
    }
    return "Desconhecido"; // Pista não associada na hash
}

// ====================================================================
// === FUNÇÕES DE EXPLORAÇÃO E JULGAMENTO ===
// ====================================================================

/**
 * @brief Permite ao jogador navegar interativamente pela mansão e coleta pistas.
 * @param atual O cômodo onde o jogador está atualmente.
 * @param pistasColetadas Ponteiro para a raiz da BST de pistas.
 * @param tabelaHash Ponteiro para a tabela Hash de suspeitos.
 */
void explorarSalas(Sala *atual, PistaNode **pistasColetadas, HashTable *tabelaHash) {
    char escolha;
    char *suspeito;
    
    printf("\n--> Localizacao: **%s**\n", atual->nome);

    // 1. Coleta de Pista
    if (strcmp(atual->pista, "Nenhuma pista.") != 0 && strlen(atual->pista) > 0) {
        // Verifica na Hash se a pista aponta para um suspeito
        suspeito = encontrarSuspeito(tabelaHash, atual->pista);

        if (strcmp(suspeito, "Desconhecido") != 0) {
            // Se houver suspeito, armazena a pista na BST
            *pistasColetadas = inserirPista(*pistasColetadas, atual->pista);
            printf("🔍 Pista Encontrada! Conteudo: '%s'\n", atual->pista);
            printf("  (Esta pista aponta para: %s)\n", suspeito);
        } else {
             printf("🚫 Nenhuma pista valida neste comodo.\n");
        }
    } else {
        printf("🚫 Nenhuma pista a coletar neste comodo.\n");
    }

    // 2. Opções de Navegação
    printf("\nOpcoes de Caminho:\n");
    
    if (atual->esquerda != NULL) {
        printf(" [e] Esquerda: Ir para **%s**\n", atual->esquerda->nome);
    }
    if (atual->direita != NULL) {
        printf(" [d] Direita: Ir para **%s**\n", atual->direita->nome);
    }
    printf(" [s] Sair: Encerrar a busca e acusar\n");
    printf("Escolha: ");
    
    if (scanf(" %c", &escolha) != 1) {
        escolha = ' '; 
        limparBuffer();
    }
    limparBuffer();

    if (escolha == 's' || escolha == 'S') {
        printf("🛑 Exploracao encerrada pelo jogador na sala: %s.\n", atual->nome);
        return;
    } 
    else if ((escolha == 'e' || escolha == 'E') && atual->esquerda != NULL) {
        // Explora a esquerda recursivamente
        explorarSalas(atual->esquerda, pistasColetadas, tabelaHash);
    } 
    else if ((escolha == 'd' || escolha == 'D') && atual->direita != NULL) {
        // Explora a direita recursivamente
        explorarSalas(atual->direita, pistasColetadas, tabelaHash);
    } 
    else {
        // Trata opções inválidas ou caminhos bloqueados
        printf("⚠️ Caminho invalido ou bloqueado. Tente novamente.\n");
        // Permite ao jogador tentar de novo na mesma sala, chamando a si mesma
        explorarSalas(atual, pistasColetadas, tabelaHash); 
    }
}

/**
 * @brief Função recursiva para contar quantas pistas na BST coletada apontam para o acusado.
 * @param bstRaiz A raiz da BST de pistas coletadas.
 * @param tabelaHash Ponteiro para a tabela Hash de suspeitos.
 * @param acusado O nome do suspeito sendo checado.
 * @return A contagem de pistas que incriminam o acusado.
 */
int contarPistasParaSuspeito(PistaNode *bstRaiz, HashTable *tabelaHash, const char *acusado) {
    if (bstRaiz == NULL) {
        return 0;
    }
    
    int count = 0;
    
    // Percurso In-ordem
    count += contarPistasParaSuspeito(bstRaiz->esquerda, tabelaHash, acusado);
    
    // Verifica o nó atual
    char *suspeitoDaPista = encontrarSuspeito(tabelaHash, bstRaiz->conteudo);
    if (strcmp(suspeitoDaPista, acusado) == 0) {
        count++;
    }
    
    count += contarPistasParaSuspeito(bstRaiz->direita, tabelaHash, acusado);
    
    return count;
}


/**
 * @brief Conduz a fase de julgamento final, listando pistas e verificando a acusação.
 * @param acusado Nome do suspeito a ser acusado (inicialmente um placeholder).
 * @param tabelaHash Ponteiro para a tabela Hash.
 * @param coletadas A raiz da BST de pistas coletadas.
 */
void verificarSuspeitoFinal(const char *acusado, HashTable *tabelaHash, PistaNode *coletadas) {
    char acusacao[SUSPEITO_MAX];
    int contagemPistas = 0;

    printf("\n--- Pistas Coletadas (Em Ordem Alfabética) ---\n");
    if (coletadas == NULL) {
        printf("Nenhuma pista foi coletada durante a exploracao.\n");
        printf("==============================================================\n");
        printf("❌ RESULTADO: Nao ha evidencias suficientes para uma acusacao.\n");
        return;
    }
    
    exibirPistas(coletadas);
    printf("--------------------------------------------------------------\n");
    
    printf("Qual suspeito voce acusa (Ex: Professor Plum, Madame Celeste, Chef Pierre)?\n");
    printf("Acusacao: ");
    if (scanf(" %49[^\n]", acusacao) != 1) { // Lê até 49 caracteres, ignorando a nova linha
        limparBuffer();
        printf("Acusacao invalida. Tentativa de fuga! \n");
        return;
    }
    limparBuffer();

    // 1. Conta quantas pistas coletadas incriminam o acusado
    contagemPistas = contarPistasParaSuspeito(coletadas, tabelaHash, acusacao);

    printf("\n--> Verificando o historico do caso...\n");
    printf("Total de pistas encontradas contra %s: %d\n", acusacao, contagemPistas);
    
    // 2. Verifica a condição de vitória (pelo menos duas pistas)
    if (contagemPistas >= 2) {
        printf("🎉 **ACUSAÇÃO BEM-SUCEDIDA!** 🎉\n");
        printf("O caso contra %s e solido, com %d evidencias cruciais.\n", acusacao, contagemPistas);
    } else {
        printf("❌ **ACUSAÇÃO FRACASSADA.** ❌\n");
        printf("As evidencias (%d pistas) nao sao suficientes para condenar %s.\n", contagemPistas, acusacao);
        printf("Voce precisa de pelo menos 2 pistas para sustentar a acusacao.\n");
    }
}