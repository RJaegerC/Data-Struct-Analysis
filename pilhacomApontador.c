/****************************************************************** 
 Autor: Ravi Jaeger                                            
 ******************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct pilha Pilha;
typedef struct pilhaNo PilhaNo;

struct pilha {
    PilhaNo *topo;
};

struct pilhaNo{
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
    PilhaNo *prox;
};

// Cria a pilha //
Pilha* criarPilha() {
    Pilha *novaPilha = (Pilha*) malloc(sizeof(Pilha)); 
    if (novaPilha == NULL) { // Verifica se a alocação foi bem-sucedida
        printf("Erro ao criar a pilha! Memoria insuficiente.\n");
        exit(1); // Sai do programa em caso de erro
    }
    novaPilha->topo = NULL; 
    printf("Pilha criada com sucesso!\n");
    return novaPilha;
}


// funcao para inserir um elemento na pilha, no topo //
int push(Pilha *pilha, PilhaNo *novoNo) {
    if (novoNo == NULL) {
        printf("Erro ao inserir elemento na pilha! Nó inválido.\n");
        return -1; 
    }

    // Inserir o no no topo da pilha //
    novoNo->prox = pilha->topo; 
    pilha->topo = novoNo;       

    printf("Elemento inserido com sucesso na pilha!\n");
    return 0; 
}



// funcao para remover um elemento na pilha, no topo //
int pop(Pilha *pilha) {
    if (ehVazia(pilha)) {
        printf("Erro: A pilha esta vazia! Nao eh possível remover um elemento.\n");
        return -1; 
    }

    PilhaNo *temp = pilha->topo;

    pilha->topo = pilha->topo->prox;
  
    free(temp);

    printf("Elemento removido com sucesso da pilha!\n");
    return 0; 
}


// funcao para verificar se a pilha esta vazia //
int ehVazia(Pilha *pilha) {
    if (pilha->topo == NULL) {  
        return 1;  
    }
    return 0;  
}


// funcao para ver o conteudo do topo da pilha //
PilhaNo* verTopo(Pilha *pilha) {
    if (pilha == NULL) {
        printf("A Pilha nao foi criada.\n");
        return NULL;  
    }

    if (pilha->topo == NULL) {
        printf("A pilha esta vazia.\n");
        return NULL;  
    }

    // Retorna o topo da pilha usando o ponteiro para o primeiro elemento //
    return pilha->topo;
}


// funcao para excluir a pilha e torna-la vazia //
void excluirPilha(Pilha* p) { 
    for (; !ehVazia(p); pop(p)) {
        // O loop continua enquanto a pilha não estiver vazia //
        
    }
    free(p);  

    printf("Pilha excluida com sucesso!\n");
}

// funcao para salvar elementos da pilha em um arquivo txt //
#include <stdio.h>
#include <stdlib.h>

void salvarDados(Pilha *pilha, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "w");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s para salvar os dados!\n", nomeArquivo);
        return;
    }


    if (ehVazia(pilha)) {
        printf("A pilha está vazia, nada a salvar.\n");
        fclose(arquivo);
        return;
    }

    // Percorrer a pilha e salvar os dados dos nos usando a variavel atual //
    PilhaNo *atual = pilha->topo;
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

        // Avanca para o próximo no da pilha //
        atual = atual->prox;
    }

    fclose(arquivo);
    printf("Dados salvos com sucesso no arquivo %s!\n", nomeArquivo);
}


// funcao para carregar os elementos da pilha salvos //
void carregarDados(Pilha *pilha, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s para carregar os dados!\n", nomeArquivo);
        return;
    }

    // Variáveis temporarias criadas para ler os dados do arquivo //
    PilhaNo *novoNo;
    while (!feof(arquivo)) {
        novoNo = (PilhaNo *)malloc(sizeof(PilhaNo));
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

        push(pilha, novoNo);

        char linha[100];
        fgets(linha, sizeof(linha), arquivo);
    }

    fclose(arquivo);
    printf("Dados carregados com sucesso do arquivo %s!\n", nomeArquivo);
}

int main() {
    Pilha *pilha = criarPilha();
    int opcao;
    do {
        printf("\nMenu:\n");
        printf("1. Adicionar lixeira (Push)\n");
        printf("2. Remover lixeira (Pop)\n");
        printf("3. Verificar se a pilha esta vazia\n");
        printf("4. Excluir pilha\n");
        printf("5. Salvar dados no arquivo\n");
        printf("6. Carregar dados do arquivo\n");
        printf("7. Ver topo da pilha\n");
        printf("8. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1: {
                PilhaNo *novoNo = (PilhaNo *)malloc(sizeof(PilhaNo));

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

                push(pilha, novoNo);
                break;
            }
            case 2:
                pop(pilha);
                break;
            case 3:
                if (ehVazia(pilha)) {
                    printf("A pilha esta vazia.\n");
                } else {
                    printf("A pilha nao esta vazia.\n");
                }
                break;
            case 4:
                excluirPilha(pilha);
                pilha = criarPilha(); // Recria a pilha vazia
                break;
            case 5:
                salvarDados(pilha, "pilha_apontador.txt");
                break;
            case 6:
                carregarDados(pilha, "pilha_apontador.txt");
                break;
            case 7: {
                PilhaNo *topo = verTopo(pilha);
                if (topo != NULL) {
                    printf("Topo da pilha - ID Lixeira: %d\n", topo->idLixeira);
                    printf("Topo da pilha - Area Base: %.2f\n", topo->areaBase);
                    printf("Topo da pilha - Raio: %.2f\n", topo->raio);
                    printf("Topo da pilha - Pi: %.2f\n", topo->pi);
                    printf("Topo da pilha - Altura: %.2f\n", topo->altura);
                    printf("Topo da pilha - Volume: %.2f\n", topo->volume);
                    printf("Topo da pilha - Capacidade de Armazenamento: %.2f\n", topo->capacidadeArmazenamento);
                    printf("Topo da pilha - Tipo: %s\n", topo->tipo);
                    printf("Topo da pilha - Cor: %s\n", topo->cor);
                    printf("Topo da pilha - Valor: %d\n", topo->valor);
                    printf("Topo da pilha - Disponibilidade: %c\n", topo->disponibilidade);
                }
                break;
            }
            case 8:
                printf("Saindo do programa.\n");
                break;
            default:
                printf("Opcao invalida.\n");
                break;
        }
    } while(opcao != 8);

    excluirPilha(pilha);
    return 0;
}