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
    int contadorElementosLista;
} Lista;

/* Função para criar uma lista */
void criarLista(Lista* lista) {
    lista->contadorElementosLista = 0;
}

/* Função para inserir um elemento no final da lista */
int inserirElemento(Lista* lista, Lixeira lixeira) {
    // Verifica se o id da lixeira ja existe //
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i].idLixeira == lixeira.idLixeira) {
            printf("Erro: O ID %d ja esta em uso. Escolha um ID unico.\n", lixeira.idLixeira);
            return 0; 
        }
    }

    if (lista->contadorElementosLista < TAM) {
        // Inserindo o elemento no final da lista //
        lista->lixeiras[lista->contadorElementosLista] = lixeira;
        lista->contadorElementosLista++;
        printf("Elemento inserido com sucesso na posicao %d.\n", lista->contadorElementosLista - 1);
        return 1;
    }

    printf("Nao pode inserir o elemento. Lista cheia.\n");
    return 0;
}

/* Função para inserir um elemento no início da lista */
int inserirElementoInicio(Lista* lista, Lixeira lixeira) {
    // Verifica se o id da lixeira existe //
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i].idLixeira == lixeira.idLixeira) {
            printf("Erro: O ID %d ja esta em uso. Escolha um ID unico.\n", lixeira.idLixeira);
            return 0; 
        }
    }

    if (lista->contadorElementosLista < TAM) {
        // Deslocando os elementos para a direita para abrir espaço no inicio do vetor //
        for (int i = lista->contadorElementosLista; i > 0; i--) {
            lista->lixeiras[i] = lista->lixeiras[i - 1];
        }
        
        lista->lixeiras[0] = lixeira;
        lista->contadorElementosLista++;
        printf("Elemento inserido com sucesso na posição 0.\n");
        return 1;
    }

    printf("Nao pode inserir o elemento. Lista cheia.\n");
    return 0;
}

/* Função para inserir um id de elemento */
int inserirElementoID(Lista *lista, int posicao, Lixeira lixeira) {
    int i;

    // Verifica se o id da lixeira ja existe //
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i].idLixeira == lixeira.idLixeira) {
            printf("Erro: O ID %d ja esta em uso. Escolha um ID unico.\n", lixeira.idLixeira);
            return 0; // Retorna 0 se o ID já existe
        }
    }

    // Verificando se existe espaço para inserir mais um elemento//
    if (lista->contadorElementosLista < TAM) {
        // Verificando se a posicao esta dentro do intervalo permitido //
        if (posicao >= 0 && posicao <= lista->contadorElementosLista) {
            // Deslocando os elementos apos a posicao para o final da lista no vetor //
            for (i = lista->contadorElementosLista; i > posicao; --i) {
                lista->lixeiras[i] = lista->lixeiras[i - 1];
            }
            // Inserindo o novo elemento na posição indicada pelo usuario //
            lista->lixeiras[posicao] = lixeira;
            ++(lista->contadorElementosLista);
            printf("Lixeira inserida na posicao %d com sucesso!\n", posicao);
        } else {
            printf("Posicao fora do intervalo permitido\n");
        }
    } else {
        printf("Espaço esgotado\n");
        return 0;
    }

    return 1;
}

/* Função para remover um elemento da lista */
int removerElemento(Lista* lista, int id) {
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i].idLixeira == id) {
            for (int j = i; j < lista->contadorElementosLista - 1; j++) {
                lista->lixeiras[j] = lista->lixeiras[j + 1];
            }
            lista->contadorElementosLista--;
            return 1;
        }
    }
    return 0;
}

/* Função para atualizar um elemento na lista */
int atualizarElemento(Lista* lista, int id, Lixeira novaLixeira) {
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i].idLixeira == id) {
            // Atualiza o elemento correspondente //
            lista->lixeiras[i] = novaLixeira;
            return 1; 
        }
    }

    printf("Erro: Nenhuma lixeira com o ID %d foi encontrada na lista.\n", id);
    return 0;
}

/* Função para imprimir todos os elementos da lista */
void imprimirElementos(Lista* lista) {
    if (lista->contadorElementosLista == 0) {
        printf("Nenhuma lixeira na lista.\n");
        return;
    }

    for (int i = 0; i < lista->contadorElementosLista; i++) {
        printf("Posicao: %d | ID: %d, area base: %f, Raio %f, PI %f, Altura %f, Volume %f, Capacidade Armazenamento %f, Tipo: %s, Cor: %s, Disponibilidade: %c\n",
               i, 
               lista->lixeiras[i].idLixeira,
               lista->lixeiras[i].areaBase,
               lista->lixeiras[i].raio,
               lista->lixeiras[i].pi,
               lista->lixeiras[i].altura,
               lista->lixeiras[i].volume,
               lista->lixeiras[i].capacidadeArmazenamento,
               lista->lixeiras[i].tipo,
               lista->lixeiras[i].cor,
               lista->lixeiras[i].disponibilidade);
    }
}

/* Função para buscar a posicao de um elemento por id */
int buscarElementoPosicao(Lista* lista, int id) {
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i].idLixeira == id) {
            return i; 
        }
    }
    return -1; 
}

/* Função para mostrar o tamanho da lista */
int tamanhoLista(Lista* lista) {
    return lista->contadorElementosLista;
}

/* Função para salvar os dados da lista em um arquivo */
void salvarDados(Lista* lista, const char *nomeArquivo) {
    if (lista->contadorElementosLista > 0) {
        FILE* arquivo = fopen(nomeArquivo, "w");
        if (arquivo == NULL) {
            printf("Erro ao abrir o arquivo para salvar a lista.\n");
            return;
        }

        // Escrevendo os dados da lista no arquivo //
        for (int i = 0; i < lista->contadorElementosLista; i++) {
            fprintf(arquivo, "ID: %d, area base: %.2f, Raio %.2f, PI %f, Altura %.2f, Volume %.2f, Capacidade Armazenamento %.2f, Tipo: %s, Cor: %s, Disponibilidade: %c\n", 
            lista->lixeiras[i].idLixeira,
               lista->lixeiras[i].areaBase,
               lista->lixeiras[i].raio,
               lista->lixeiras[i].pi,
               lista->lixeiras[i].altura,
               lista->lixeiras[i].volume,
               lista->lixeiras[i].capacidadeArmazenamento,
               lista->lixeiras[i].tipo,
               lista->lixeiras[i].cor,
               lista->lixeiras[i].disponibilidade);
        }

        fclose(arquivo);
        printf("Lista salva com sucesso!\n");
    } else {
        printf("A lista está vazia ou nao foi criada.\n");
    }
}

/* Função para carregar os dados de um arquivo */
void carregarDados(Lista *lista, const char* nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para leitura ou arquivo inexistente!\n");
        return;
    }

    Lixeira lixeira;
    while (fscanf(arquivo, "%d %49s %49s", 
        &lixeira.idLixeira, 
        lixeira.tipo, 
        lixeira.cor) == 3) {
        printf("Lendo: ID=%d, Tipo=%s, Cor=%s\n", lixeira.idLixeira, lixeira.tipo, lixeira.cor);
    }

    fclose(arquivo); 
    printf("Dados carregados com sucesso!\n");
}

void excluirLista(Lista* lista) {
    lista->contadorElementosLista = 0;
    printf("Lista excluida com sucesso. Todos os elementos foram removidos.\n");
}


int main() {
    Lista lista;
    criarLista(&lista);
    int opcao;
    int id;
    Lixeira lixeira;

    do {
        printf("\nMenu:\n");
        printf("1. Inserir elemento\n");
        printf("2. Inserir elemento no inicio\n");
        printf("3. Inserir elemento em posicao especifica\n");
        printf("4. Remover elemento\n");
        printf("5. Atualizar elemento\n");
        printf("6. Imprimir elementos\n");
        printf("7. Buscar posicao do elemento\n");
        printf("8. Tamanho da lista\n");
        printf("9. Salvar dados\n");
        printf("10. Carregar dados\n");
        printf("11. Excluir lista\n");
        printf("12. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite o ID da lixeira: ");
                scanf("%d", &lixeira.idLixeira);

                printf("Digite a area base da lixeira: ");
                scanf("%f", &lixeira.areaBase);

                printf("Digite o raio da lixeira: ");
                scanf("%f", &lixeira.raio);

                printf("Digite o valor de PI: ");
                scanf("%f", &lixeira.pi);

                printf("Digite a altura da lixeira: ");
                scanf("%f", &lixeira.altura);

                printf("Digite o volume da lixeira: ");
                scanf("%f", &lixeira.volume);

                printf("Digite a capacidade de armazenamento da lixeira: ");
                scanf("%f", &lixeira.capacidadeArmazenamento);

                printf("Digite o tipo da lixeira: ");
                scanf("%s", lixeira.tipo);

                printf("Digite a cor da lixeira: ");
                scanf("%s", lixeira.cor);

                printf("Digite a disponibilidade da lixeira (S/N): ");
                scanf(" %c", &lixeira.disponibilidade);
                inserirElemento(&lista, lixeira);
                break;
            case 2:
                printf("Digite o ID da lixeira: ");
                scanf("%d", &lixeira.idLixeira);

                printf("Digite a área base da lixeira: ");
                scanf("%f", &lixeira.areaBase);

                printf("Digite o raio da lixeira: ");
                scanf("%f", &lixeira.raio);

                printf("Digite o valor de PI: ");
                scanf("%f", &lixeira.pi);

                printf("Digite a altura da lixeira: ");
                scanf("%f", &lixeira.altura);

                printf("Digite o volume da lixeira: ");
                scanf("%f", &lixeira.volume);

                printf("Digite a capacidade de armazenamento da lixeira: ");
                scanf("%f", &lixeira.capacidadeArmazenamento);

                printf("Digite o tipo da lixeira: ");
                scanf("%s", lixeira.tipo);

                printf("Digite a cor da lixeira: ");
                scanf("%s", lixeira.cor);

                printf("Digite a disponibilidade da lixeira (S/N): ");
                scanf(" %c", &lixeira.disponibilidade);
                inserirElementoInicio(&lista, lixeira);
                break;
            case 3:
                printf("Digite o ID da lixeira: ");
                scanf("%d", &lixeira.idLixeira);

                printf("Digite a área base da lixeira: ");
                scanf("%f", &lixeira.areaBase);

                printf("Digite o raio da lixeira: ");
                scanf("%f", &lixeira.raio);

                printf("Digite o valor de PI: ");
                scanf("%f", &lixeira.pi);

                printf("Digite a altura da lixeira: ");
                scanf("%f", &lixeira.altura);

                printf("Digite o volume da lixeira: ");
                scanf("%f", &lixeira.volume);

                printf("Digite a capacidade de armazenamento da lixeira: ");
                scanf("%f", &lixeira.capacidadeArmazenamento);

                printf("Digite o tipo da lixeira: ");
                scanf("%s", lixeira.tipo);

                printf("Digite a cor da lixeira: ");
                scanf("%s", lixeira.cor);

                printf("Digite a disponibilidade da lixeira (S/N): ");
                scanf(" %c", &lixeira.disponibilidade);
                printf("Digite a posição: ");
                int posicao;
                scanf("%d", &posicao);
                inserirElementoID(&lista, posicao, lixeira);
                break;
            case 4:
                printf("Digite o ID da lixeira para remover: ");
                scanf("%d", &id);
                if (removerElemento(&lista, id)) {
                    printf("Elemento removido com sucesso.\n");
                } else {
                    printf("Elemento não encontrado.\n");
                }
                break;
            case 5:
                printf("Digite o ID da lixeira para atualizar: ");
                scanf("%d", &id);
                
                printf("Digite a nova área base da lixeira: ");
                scanf("%f", &lixeira.areaBase);

                printf("Digite o novo raio da lixeira: ");
                scanf("%f", &lixeira.raio);

                printf("Digite o novo valor de PI: ");
                scanf("%f", &lixeira.pi);

                printf("Digite a nova altura da lixeira: ");
                scanf("%f", &lixeira.altura);

                printf("Digite o novo volume da lixeira: ");
                scanf("%f", &lixeira.volume);

                printf("Digite a nova capacidade de armazenamento da lixeira: ");
                scanf("%f", &lixeira.capacidadeArmazenamento);

                printf("Digite o novo tipo da lixeira: ");
                scanf("%s", lixeira.tipo);

                printf("Digite a nova cor da lixeira: ");
                scanf("%s", lixeira.cor);

                printf("Digite a nova disponibilidade da lixeira (S/N): ");
                scanf(" %c", &lixeira.disponibilidade);
                if (atualizarElemento(&lista, id, lixeira)) {
                    printf("Elemento atualizado com sucesso.\n");
                } else {
                    printf("Elemento não encontrado.\n");
                }
                break;
            case 6:
                imprimirElementos(&lista);
                break;
            case 7:
                printf("Digite o ID da lixeira para buscar: ");
                scanf("%d", &id);
                int posicaoElemento = buscarElementoPosicao(&lista, id);
                if (posicaoElemento != -1) {
                    printf("Elemento encontrado na posição %d.\n", posicaoElemento);
                } else {
                    printf("Elemento não encontrado.\n");
                }
                break;
            case 8:
                printf("Tamanho da lista: %d\n", tamanhoLista(&lista));
                break;
            case 9:
                salvarDados(&lista, "listaVetor.txt");
                break;
            case 10:
                carregarDados(&lista, "listaVetor.txt");
                break;
            case 11:
                excluirLista(&lista);
                break;
                case 12:
                printf("saindo...");
                break;
            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 12);

    return 0;
}
