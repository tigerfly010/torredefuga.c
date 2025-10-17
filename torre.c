#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20

typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

// Funções de ordenação
void bubbleSortNome(Componente torre[], int qtd, int *comparacoes);
void insertionSortTipo(Componente torre[], int qtd, int *comparacoes);
void selectionSortPrioridade(Componente torre[], int qtd, int *comparacoes);

// Busca binária
int buscaBinariaPorNome(Componente torre[], int qtd, char chave[], int *comparacoes);

// Exibição
void mostrarComponentes(Componente torre[], int qtd);

// Medição de tempo
void medirTempo(void (*algoritmo)(Componente[], int, int*), Componente torre[], int qtd, int *comparacoes, const char *nomeAlg);

// Função principal
int main() {
    Componente torre[MAX_COMPONENTES];
    int qtd = 0;
    int opcao, comparacoes;
    char chave[30];

    do {
        printf("\n=== TORRE DE FUGA ===\n");
        printf("1 - Cadastrar componente\n");
        printf("2 - Ordenar por nome (Bubble Sort)\n");
        printf("3 - Ordenar por tipo (Insertion Sort)\n");
        printf("4 - Ordenar por prioridade (Selection Sort)\n");
        printf("5 - Buscar componente-chave por nome (Busca Binaria)\n");
        printf("6 - Mostrar todos os componentes\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // Limpa \n

        switch(opcao) {
            case 1:
                if (qtd >= MAX_COMPONENTES) {
                    printf("Limite de componentes atingido!\n");
                    break;
                }
                printf("Digite o nome do componente: ");
                fgets(torre[qtd].nome, 30, stdin);
                torre[qtd].nome[strcspn(torre[qtd].nome, "\n")] = '\0';

                printf("Digite o tipo do componente: ");
                fgets(torre[qtd].tipo, 20, stdin);
                torre[qtd].tipo[strcspn(torre[qtd].tipo, "\n")] = '\0';

                printf("Digite a prioridade (1 a 10): ");
                scanf("%d", &torre[qtd].prioridade);
                getchar();

                qtd++;
                printf("Componente cadastrado!\n");
                break;

            case 2:
                comparacoes = 0;
                medirTempo(bubbleSortNome, torre, qtd, &comparacoes, "Bubble Sort por Nome");
                printf("Comparacoes realizadas: %d\n", comparacoes);
                mostrarComponentes(torre, qtd);
                break;

            case 3:
                comparacoes = 0;
                medirTempo(insertionSortTipo, torre, qtd, &comparacoes, "Insertion Sort por Tipo");
                printf("Comparacoes realizadas: %d\n", comparacoes);
                mostrarComponentes(torre, qtd);
                break;

            case 4:
                comparacoes = 0;
                medirTempo(selectionSortPrioridade, torre, qtd, &comparacoes, "Selection Sort por Prioridade");
                printf("Comparacoes realizadas: %d\n", comparacoes);
                mostrarComponentes(torre, qtd);
                break;

            case 5:
                printf("Digite o nome do componente-chave: ");
                fgets(chave, 30, stdin);
                chave[strcspn(chave, "\n")] = '\0';
                comparacoes = 0;
                int pos = buscaBinariaPorNome(torre, qtd, chave, &comparacoes);
                printf("Comparacoes realizadas na busca binaria: %d\n", comparacoes);
                if (pos != -1) {
                    printf("Componente encontrado!\n");
                    printf("Nome: %s | Tipo: %s | Prioridade: %d\n", torre[pos].nome, torre[pos].tipo, torre[pos].prioridade);
                } else {
                    printf("Componente nao encontrado!\n");
                }
                break;

            case 6:
                mostrarComponentes(torre, qtd);
                break;

            case 0:
                printf("Saindo do sistema...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while(opcao != 0);

    return 0;
}

// === Funções de ordenação ===
void bubbleSortNome(Componente torre[], int qtd, int *comparacoes) {
    for (int i = 0; i < qtd - 1; i++) {
        for (int j = 0; j < qtd - i - 1; j++) {
            (*comparacoes)++;
            if (strcmp(torre[j].nome, torre[j+1].nome) > 0) {
                Componente tmp = torre[j];
                torre[j] = torre[j+1];
                torre[j+1] = tmp;
            }
        }
    }
}

void insertionSortTipo(Componente torre[], int qtd, int *comparacoes) {
    for (int i = 1; i < qtd; i++) {
        Componente chave = torre[i];
        int j = i - 1;
        while (j >= 0) {
            (*comparacoes)++;
            if (strcmp(torre[j].tipo, chave.tipo) > 0) {
                torre[j+1] = torre[j];
                j--;
            } else break;
        }
        torre[j+1] = chave;
    }
}

void selectionSortPrioridade(Componente torre[], int qtd, int *comparacoes) {
    for (int i = 0; i < qtd - 1; i++) {
        int min = i;
        for (int j = i + 1; j < qtd; j++) {
            (*comparacoes)++;
            if (torre[j].prioridade < torre[min].prioridade) {
                min = j;
            }
        }
        if (min != i) {
            Componente tmp = torre[i];
            torre[i] = torre[min];
            torre[min] = tmp;
        }
    }
}

// === Busca binária ===
int buscaBinariaPorNome(Componente torre[], int qtd, char chave[], int *comparacoes) {
    int inicio = 0, fim = qtd - 1;
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        (*comparacoes)++;
        int cmp = strcmp(torre[meio].nome, chave);
        if (cmp == 0) return meio;
        else if (cmp < 0) inicio = meio + 1;
        else fim = meio - 1;
    }
    return -1;
}

// === Mostrar componentes ===
void mostrarComponentes(Componente torre[], int qtd) {
    if (qtd == 0) {
        printf("Nenhum componente cadastrado!\n");
        return;
    }
    printf("\nComponentes da torre:\n");
    for (int i = 0; i < qtd; i++) {
        printf("%d. Nome: %s | Tipo: %s | Prioridade: %d\n", i+1, torre[i].nome, torre[i].tipo, torre[i].prioridade);
    }
}

// === Medir tempo ===
void medirTempo(void (*algoritmo)(Componente[], int, int*), Componente torre[], int qtd, int *comparacoes, const char *nomeAlg) {
    clock_t inicio = clock();
    algoritmo(torre, qtd, comparacoes);
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    printf("%s concluido em %.6f segundos.\n", nomeAlg, tempo);
}


