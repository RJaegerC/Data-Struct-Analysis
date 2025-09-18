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
    int topo;
} Pilha;

// Cria a pilha //
void criarPilha(Pilha *pilha) {
    pilha->topo = -1;  // Pilha vazia, topo é -1
}

// funcao para inserir um elemento na pilha, no topo //
void push(Pilha *pilha) {
    if (pilha->topo == TAM - 1) {
        printf("Pilha cheia. Nao e possivel adicionar mais elementos.\n");
    } else {
        pilha->topo++;
        Lixeira novaLixeira;
        printf("Digite os dados da nova lixeira:\n");
        printf("ID Lixeira: ");
        scanf("%d", &novaLixeira.idLixeira);
        printf("Area Base: ");
        scanf("%f", &novaLixeira.areaBase);
        printf("Raio: ");
        scanf("%f", &novaLixeira.raio);
        printf("Pi: ");
        scanf("%f", &novaLixeira.pi);
        printf("Altura: ");
        scanf("%f", &novaLixeira.altura);
        printf("Volume: ");
        scanf("%f", &novaLixeira.volume);
        printf("Capacidade de Armazenamento: ");
        scanf("%f", &novaLixeira.capacidadeArmazenamento);
        printf("Tipo: ");
        scanf(" %[^\n]s", novaLixeira.tipo);  // Lê string com espaços
        printf("Cor: ");
        scanf(" %[^\n]s", novaLixeira.cor);   // Lê string com espaços
        printf("Valor: ");
        scanf("%d", &novaLixeira.valor);
        printf("Disponibilidade (S/N): ");
        scanf(" %c", &novaLixeira.disponibilidade);

        pilha->lixeiras[pilha->topo] = novaLixeira;  // Adiciona a lixeira na pilha
        printf("Lixeira adicionada com sucesso!\n");
    }
}

// funcao para remover um elemento na pilha, no topo //
int pop(Pilha *pilha, Lixeira *lixeira) {
    if (pilha->topo < 0) {
        printf("Erro: Pilha vazia!\n");
        return -1;  // Retorna erro se a pilha estiver vazia
    }

    *lixeira = pilha->lixeiras[pilha->topo];  // Recupera a lixeira do topo
    pilha->topo--;  // Decrementa o topo
    return 0;  // Sucesso
}

// funcao para verificar se a pilha esta vazia //
int ehVazia(Pilha *pilha) {
    if (pilha->topo == -1) {
        printf("Pilha vazia.\n");
        return 1;  // Pilha vazia
    }
    
    printf("Pilha nao vazia, com %d elemento(s).\n", pilha->topo + 1);
    return 0;  // Pilha não vazia
}

// funcao para ver o conteudo do topo da pilha //
void verTopo(Pilha *pilha) {
    if (pilha->topo >= 0) {
        Lixeira topo = pilha->lixeiras[pilha->topo];
        printf("Topo da pilha:\n");
        printf("ID Lixeira: %d\n", topo.idLixeira);
        printf("Tipo: %s\n", topo.tipo);
        printf("Cor: %s\n", topo.cor);
        printf("Area Base: %.2f\n", topo.areaBase);
        printf("Raio: %.2f\n", topo.raio);
        printf("Altura: %.2f\n", topo.altura);
        printf("Volume: %.2f\n", topo.volume);
        printf("Capacidade de Armazenamento: %.2f\n", topo.capacidadeArmazenamento);
        printf("Valor: %d\n", topo.valor);
        printf("Disponibilidade: %c\n", topo.disponibilidade);
    } else {
        printf("Pilha vazia!\n");
    }
}


// funcao para excluir a pilha e torna-la vazia //
void excluirPilha(Pilha *pilha) {
    pilha->topo = -1;  // Define topo como -1, indicando que a pilha está vazia
    printf("Pilha excluida.\n");
}

int salvarDados(Pilha *pilha, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "w");  // Abre o arquivo para escrita (cria se não existir)
    
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return -1;  // Retorna erro se não conseguir abrir o arquivo
    }

    // Percorre a pilha e grava os dados no arquivo
    for (int i = 0; i <= pilha->topo; i++) {
        fprintf(arquivo, "ID Lixeira: %d\n", pilha->lixeiras[i].idLixeira);
        fprintf(arquivo, "Area Base: %.2f\n", pilha->lixeiras[i].areaBase);
        fprintf(arquivo, "Raio: %.2f\n", pilha->lixeiras[i].raio);
        fprintf(arquivo, "Pi: %.2f\n", pilha->lixeiras[i].pi);
        fprintf(arquivo, "Altura: %.2f\n", pilha->lixeiras[i].altura);
        fprintf(arquivo, "Volume: %.2f\n", pilha->lixeiras[i].volume);
        fprintf(arquivo, "Capacidade de Armazenamento: %.2f\n", pilha->lixeiras[i].capacidadeArmazenamento);
        fprintf(arquivo, "Tipo: %s\n", pilha->lixeiras[i].tipo);
        fprintf(arquivo, "Cor: %s\n", pilha->lixeiras[i].cor);
        fprintf(arquivo, "Valor: %d\n", pilha->lixeiras[i].valor);
        fprintf(arquivo, "Disponibilidade: %c\n", pilha->lixeiras[i].disponibilidade);
        fprintf(arquivo, "\n");  // Linha em branco entre os dados de cada lixeira
    }

    fclose(arquivo);  // Fecha o arquivo após gravar
    printf("Dados salvos com sucesso no arquivo '%s'.\n", nomeArquivo);
    return 0;  // Retorna sucesso
}

int carregarDados(Pilha *pilha, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");  // Abre o arquivo para leitura
    
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return -1;  // Retorna erro se não conseguir abrir o arquivo
    }

    // Reseta a pilha
    pilha->topo = -1;

    // Leitura dos dados do arquivo e preenchimento da pilha
    while (fscanf(arquivo, "ID Lixeira: %d\n", &pilha->lixeiras[pilha->topo + 1].idLixeira) == 1) {
        fscanf(arquivo, "Area Base: %f\n", &pilha->lixeiras[pilha->topo + 1].areaBase);
        fscanf(arquivo, "Raio: %f\n", &pilha->lixeiras[pilha->topo + 1].raio);
        fscanf(arquivo, "Pi: %f\n", &pilha->lixeiras[pilha->topo + 1].pi);
        fscanf(arquivo, "Altura: %f\n", &pilha->lixeiras[pilha->topo + 1].altura);
        fscanf(arquivo, "Volume: %f\n", &pilha->lixeiras[pilha->topo + 1].volume);
        fscanf(arquivo, "Capacidade de Armazenamento: %f\n", &pilha->lixeiras[pilha->topo + 1].capacidadeArmazenamento);
        fscanf(arquivo, "Tipo: %s\n", pilha->lixeiras[pilha->topo + 1].tipo);
        fscanf(arquivo, "Cor: %s\n", pilha->lixeiras[pilha->topo + 1].cor);
        fscanf(arquivo, "Valor: %d\n", &pilha->lixeiras[pilha->topo + 1].valor);
        fscanf(arquivo, "Disponibilidade: %c\n", &pilha->lixeiras[pilha->topo + 1].disponibilidade);

        pilha->topo++;  // Atualiza o topo após cada inserção
        fscanf(arquivo, "\n");  // Pula a linha em branco entre os dados de cada lixeira
    }

    fclose(arquivo);  // Fecha o arquivo após leitura
    printf("Dados carregados com sucesso do arquivo '%s'.\n", nomeArquivo);
    return 0;  // Retorna sucesso
}

int main() {
    Pilha pilha;
    Lixeira lixeiraRemovida;  // Variável para armazenar a lixeira removida
    int opcao;

    criarPilha(&pilha);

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

        switch (opcao) {
            case 1:
                push(&pilha);
                break;
            case 2:
                if (pop(&pilha, &lixeiraRemovida) == 0) {
                    printf("Lixeira removida: ID %d\n", lixeiraRemovida.idLixeira);
                }
                break;
            case 3:
                ehVazia(&pilha);
                break;
            case 4:
                excluirPilha(&pilha);
                break;
            case 5:
                salvarDados(&pilha, "pilha_vetor.txt");
                break;
            case 6:
                carregarDados(&pilha, "pilha_vetor.txt");
                break;
            case 7:
                verTopo(&pilha);
                break;
            case 8:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 8);

    return 0;
}
