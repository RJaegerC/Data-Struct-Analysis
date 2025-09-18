/****************************************************************** 
 Autor: Ravi Jaeger                                            
 ******************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 5 /* Define o total de exemplares */

typedef struct {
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
} Lixeira;

typedef struct {
    Lixeira lixeiras[TAM];
    int frente;
    int tras;
} Fila;

// Cria a Fila //
void criarFila(Fila *fila) {
    fila->frente = 0;
    fila->tras = -1;
}

// Função para inserir um elemento na Fila, primeira posição //
int enqueue(Fila *fila, Lixeira lixeira) {
    if (fila->tras == TAM - 1) {
        printf("Fila cheia!\n");
        return -1;  // Retorna erro se a fila estiver cheia
    }

    fila->tras++;
    fila->lixeiras[fila->tras] = lixeira;
    return 0;  // Sucesso
}

// Função para remover um elemento na Fila, o primeiro a entrar, é o primeiro a sair //
int dequeue(Fila *fila, Lixeira *lixeira) {
    if (fila->frente > fila->tras) { // Lógica para saber se existe uma fila, caso frente = 1 e for maior que tras, define uma fila vazia //
        printf("Erro: Fila vazia!\n");
        return -1;  // Retorna erro se a fila estiver vazia
    }

    *lixeira = fila->lixeiras[fila->frente];
    fila->frente++;
    return 0;  // Sucesso
}

// Função para deletar a Fila, reseta os padrões //
void excluirFila(Fila *fila) {
    fila->frente = 0;
    fila->tras = -1;
}

// Função para salvar os elementos da Fila, em um arquivo //
void salvarDados(Fila *fila, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "w"); // w para sempre resetar o arquivo após inserir novos dados //
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    for (int i = fila->frente; i <= fila->tras; i++) {
        fprintf(arquivo, "ID: %d, area base: %.2f, Raio %.2f, PI %.2f, Altura %.2f, Volume %.2f, Capacidade Armazenamento %.2f, Tipo: %s, Cor: %s, Valor: %d, Disponibilidade: %c\n", 
                fila->lixeiras[i].idLixeira, 
                fila->lixeiras[i].areaBase, 
                fila->lixeiras[i].raio,
                fila->lixeiras[i].pi, 
                fila->lixeiras[i].altura, 
                fila->lixeiras[i].volume, 
                fila->lixeiras[i].capacidadeArmazenamento,
                fila->lixeiras[i].tipo, 
                fila->lixeiras[i].cor,  
                fila->lixeiras[i].valor, 
                fila->lixeiras[i].disponibilidade);
    }

    fclose(arquivo);
    printf("Dados salvos com sucesso!\n");
}

// Função para inserir os elementos da Fila //
void carregarDados(Fila *fila, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    Lixeira lixeira;
    while (fscanf(arquivo, "%d %f %f %f %f %f %f %s %s %d %c", 
                  &lixeira.idLixeira, 
                  &lixeira.areaBase, 
                  &lixeira.raio,
                  &lixeira.pi, 
                  &lixeira.altura, 
                  &lixeira.volume, 
                  &lixeira.capacidadeArmazenamento, 
                  lixeira.tipo, 
                  lixeira.cor, 
                  &lixeira.valor, 
                  &lixeira.disponibilidade) != EOF) {
        if (fila->tras < TAM - 1) {  // Verifica se a fila tem espaço
            enqueue(fila, lixeira);
        } else {
            break;  // A fila está cheia, interrompendo o carregamento dos dados
        }
    }

    fclose(arquivo);
    printf("Dados carregados com sucesso!\n");
}

int main() {
    Fila fila;
    Lixeira lixeira;
    int opcao;

    criarFila(&fila);

    do {
        printf("\nMenu:\n");
        printf("1. Adicionar lixeira (Enqueue)\n");
        printf("2. Remover lixeira (Dequeue)\n");
        printf("3. Excluir fila\n");
        printf("4. Salvar dados no arquivo\n");
        printf("5. Carregar dados do arquivo\n");
        printf("6. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite os dados da lixeira:\n");
                printf("ID: ");
                scanf("%d", &lixeira.idLixeira);
                printf("Area Base: ");
                scanf("%f", &lixeira.areaBase);
                printf("Raio: ");
                scanf("%f", &lixeira.raio);
                printf("PI: ");
                scanf("%f", &lixeira.pi);
                printf("Altura: ");
                scanf("%f", &lixeira.altura);
                printf("Volume: ");
                scanf("%f", &lixeira.volume);
                printf("Capacidade de Armazenamento: ");
                scanf("%f", &lixeira.capacidadeArmazenamento);
                printf("Tipo: ");
                scanf("%s", lixeira.tipo);
                printf("Cor: ");
                scanf("%s", lixeira.cor);
                printf("Valor: ");
                scanf("%d", &lixeira.valor);
                printf("Disponibilidade (S/N): ");
                scanf(" %c", &lixeira.disponibilidade);  
                enqueue(&fila, lixeira);
                break;
            case 2:
                if (dequeue(&fila, &lixeira) == 0) {
                    printf("Lixeira removida: ID %d\n", lixeira.idLixeira);
                }
                break;
            case 3:
                excluirFila(&fila);
                printf("Fila excluida!\n");
                break;
            case 4:
                salvarDados(&fila, "fila_lixeira.txt");
                break;
            case 5:
                carregarDados(&fila, "fila_lixeira.txt");
                break;
            case 6:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 6);

    return 0;
}
