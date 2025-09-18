/****************************************************************** 
 Autor: Ravi Jaeger                                            
 ******************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct fila Fila;
typedef struct filaNo FilaNo;

struct fila {
    FilaNo *inicio;
    FilaNo *fim;
};

struct filaNo {
    int idLixeira;
    float areaBase;
    float raio;
    float pi;
    float altura;
    float volume;
    float capacidadeArmazenamento;
    char tipo[80];
    char cor[40];
    int valor;
    char disponibilidade;
    FilaNo *prox;
};

// Cria a Fila //
Fila* criarFila() {
    Fila *novaFila = (Fila*) malloc(sizeof(Fila));
    if (novaFila == NULL) {
        printf("Erro ao criar a fila! Memoria insuficiente.\n");
        exit(1);
    }
    novaFila->inicio = NULL;
    novaFila->fim = NULL;
    printf("Fila criada com sucesso!\n");
    return novaFila;
}

// Funcao para inserir um elemento na Fila (enqueue) //
int enqueue(Fila *fila, FilaNo *novoNo) {
    if (novoNo == NULL) {
        printf("Erro ao inserir elemento na fila! Nó inválido.\n");
        return -1;
    }

    if (fila->fim == NULL) {
        fila->inicio = novoNo;
        fila->fim = novoNo;
    } else {
        fila->fim->prox = novoNo;
        fila->fim = novoNo;
    }

    printf("Elemento inserido com sucesso na fila!\n");
    return 0;
}

// Funcao para remover um elemento da Fila (dequeue) //
int dequeue(Fila *fila) {
    if (fila->inicio == NULL) {
        printf("Erro: A fila esta vazia! Nao eh possível remover um elemento.\n");
        return -1;
    }

    FilaNo *temp = fila->inicio;
    fila->inicio = fila->inicio->prox;

    if (fila->inicio == NULL) {  // Se a fila ficou vazia, o fim também deve ser NULL
        fila->fim = NULL;
    }

    free(temp);
    printf("Elemento removido com sucesso da fila!\n");
    return 0;
}

// Funcao para excluir a Fila e libera memória //
void excluirFila(Fila *fila) {
    while (fila->inicio != NULL) {
        dequeue(fila);
    }
    free(fila);
    printf("Fila excluída com sucesso!\n");
}

// Funcao para salvar os elementos da Fila em um arquivo //
void salvarDados(Fila *fila, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s para salvar os dados!\n", nomeArquivo);
        return;
    }

    if (fila->inicio == NULL) {
        printf("A fila está vazia, nada a salvar.\n");
        fclose(arquivo);
        return;
    }

    FilaNo *atual = fila->inicio;
    while (atual != NULL) {
        fprintf(arquivo, "ID Lixeira: %d\n", atual->idLixeira);
        fprintf(arquivo, "Área Base: %.2f\n", atual->areaBase);
        fprintf(arquivo, "Raio: %.2f\n", atual->raio);
        fprintf(arquivo, "Pi: %.2f\n", atual->pi);
        fprintf(arquivo, "Altura: %.2f\n", atual->altura);
        fprintf(arquivo, "Volume: %.2f\n", atual->volume);
        fprintf(arquivo, "Capacidade de Armazenamento: %.2f\n", atual->capacidadeArmazenamento);
        fprintf(arquivo, "Tipo: %s\n", atual->tipo);
        fprintf(arquivo, "Cor: %s\n", atual->cor);
        fprintf(arquivo, "Valor: %d\n", atual->valor);
        fprintf(arquivo, "Disponibilidade: %c\n", atual->disponibilidade);
        fprintf(arquivo, "------------------------\n");

        atual = atual->prox;
    }

    fclose(arquivo);
    printf("Dados salvos com sucesso no arquivo %s!\n", nomeArquivo);
}

// Funcao para carregar os elementos da Fila de um arquivo //
void carregarDados(Fila *fila, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s para carregar os dados!\n", nomeArquivo);
        return;
    }

    FilaNo *novoNo;
    while (!feof(arquivo)) {
        novoNo = (FilaNo *)malloc(sizeof(FilaNo));
        if (novoNo == NULL) {
            printf("Erro de alocação de memória para o nó.\n");
            fclose(arquivo);
            return;
        }

        if (fscanf(arquivo, "ID Lixeira: %d\n", &novoNo->idLixeira) != 1) break;
        fscanf(arquivo, "Área Base: %f\n", &novoNo->areaBase);
        fscanf(arquivo, "Raio: %f\n", &novoNo->raio);
        fscanf(arquivo, "Pi: %f\n", &novoNo->pi);
        fscanf(arquivo, "Altura: %f\n", &novoNo->altura);
        fscanf(arquivo, "Volume: %f\n", &novoNo->volume);
        fscanf(arquivo, "Capacidade de Armazenamento: %f\n", &novoNo->capacidadeArmazenamento);
        fscanf(arquivo, "Tipo: %s\n", novoNo->tipo);
        fscanf(arquivo, "Cor: %s\n", novoNo->cor);
        fscanf(arquivo, "Valor: %d\n", &novoNo->valor);
        fscanf(arquivo, "Disponibilidade: %c\n", &novoNo->disponibilidade);

        novoNo->prox = NULL;

        enqueue(fila, novoNo);

        char linha[100];
        fgets(linha, sizeof(linha), arquivo);
    }

    fclose(arquivo);
    printf("Dados carregados com sucesso do arquivo %s!\n", nomeArquivo);
}

int main() {
    Fila *fila = criarFila();
    int opcao;

    do {
        printf("\nMenu:\n");
        printf("1. Adicionar lixeira (enqueue)\n");
        printf("2. Remover lixeira (dequeue)\n");
        printf("3. Verificar se a fila esta vazia\n");
        printf("4. Excluir fila\n");
        printf("5. Salvar dados no arquivo\n");
        printf("6. Carregar dados do arquivo\n");
        printf("7. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1: {
                FilaNo *novoNo = (FilaNo *)malloc(sizeof(FilaNo));

                printf("Informe o ID da Lixeira: ");
                scanf("%d", &novoNo->idLixeira);

                printf("Informe a Area Base da Lixeira: ");
                scanf("%f", &novoNo->areaBase);

                printf("Informe o Raio da Lixeira: ");
                scanf("%f", &novoNo->raio);

                printf("Informe o valor de Pi: ");
                scanf("%f", &novoNo->pi);

                printf("Informe a Altura da Lixeira: ");
                scanf("%f", &novoNo->altura);

                printf("Informe o Volume da Lixeira: ");
                scanf("%f", &novoNo->volume);

                printf("Informe a Capacidade de Armazenamento da Lixeira: ");
                scanf("%f", &novoNo->capacidadeArmazenamento);

                printf("Informe o Tipo da Lixeira: ");
                scanf("%s", novoNo->tipo);

                printf("Informe a Cor da Lixeira: ");
                scanf("%s", novoNo->cor);

                printf("Informe o Valor da Lixeira: ");
                scanf("%d", &novoNo->valor);

                printf("Informe a Disponibilidade (S/N): ");
                scanf(" %c", &novoNo->disponibilidade);  // o espaço antes de %c é para consumir o \n

                enqueue(fila, novoNo);
                break;
            }
            case 2:
                dequeue(fila);
                break;
            case 3:
                if (fila->inicio == NULL) {
                    printf("A fila esta vazia.\n");
                } else {
                    printf("A fila nao esta vazia.\n");
                }
                break;
            case 4:
                excluirFila(fila);
                fila = criarFila(); // Recria a fila vazia
                break;
            case 5:
                salvarDados(fila, "fila_lixeiras.txt");
                break;
            case 6:
                carregarDados(fila, "fila_lixeiras.txt");
                break;
            case 7:
                printf("Saindo do programa.\n");
                break;
            default:
                printf("Opcao invalida.\n");
                break;
        }
    } while(opcao != 7);

    excluirFila(fila);
    return 0;
}
