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
    Lixeira *lixeiras[TAM];
    int contadorElementosLista;
} Lista;

/* Função para criar uma lista */
Lista* criarLista() {
    Lista* nova = (Lista*)malloc(sizeof(Lista));
    if (nova == NULL) {
        printf("Erro na alocacao de memoria!\n");
        return NULL;
    }
    nova->contadorElementosLista = 0;
    return nova;
}

/* Função para inserir um elemento no final da lista */
int inserirElemento(Lista* lista, Lixeira* lixeira) {
    // Verifica se o id da lixeira ja existe //
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i]->idLixeira == lixeira->idLixeira) {
            printf("Erro: O ID %d ja esta em uso. Escolha um ID unico.\n", lixeira->idLixeira);
            return 0; 
        }
    }

    if (lista->contadorElementosLista < TAM) {
        // Inserindo o elemento no final da lista
        lista->lixeiras[lista->contadorElementosLista] = lixeira;
        lista->contadorElementosLista++;

        printf("Elemento inserido com sucesso na posicao %d.\n", lista->contadorElementosLista - 1);
        return 1;
    }

    printf("Nao pode inserir o elemento. Lista cheia.\n");
    return 0;
}



/* Função para inserir um elemento no início da lista */
int inserirElementoInicio(Lista* lista, Lixeira* lixeira) {
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i]->idLixeira == lixeira->idLixeira) {
            printf("Erro: O ID %d já está em uso. Escolha um ID unico.\n", lixeira->idLixeira);
            return 0; 
        }
    }

    if (lista->contadorElementosLista < TAM) {
        for (int i = lista->contadorElementosLista; i > 0; i--) {
            lista->lixeiras[i] = lista->lixeiras[i - 1];
        }
        
        lista->lixeiras[0] = lixeira;
        lista->contadorElementosLista++;

        printf("Elemento inserido com sucesso na posicao 0.\n");
        return 1;
    }

    printf("nao pode inserir o elemento. Lista cheia.\n");
    return 0;
}

/* Função para inserir um id de elemento */
int inserirElementoID(Lista *lista, int posicao, Lixeira *lixeira) {
    int i;

    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i]->idLixeira == lixeira->idLixeira) {
            printf("Erro: O ID %d já está em uso. Escolha um ID único.\n", lixeira->idLixeira);
            return 0; 
        }
    }

    if (lista == NULL) {
        printf("A lista nao foi criada\n");
        return 0;
    }

    if (lista->contadorElementosLista < TAM) {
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
        if (lista->lixeiras[i]->idLixeira == id) {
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
int atualizarElemento(Lista* lista, int id, Lixeira* novaLixeira) {
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i]->idLixeira == id) {
            *lista->lixeiras[i] = *novaLixeira;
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
        if (lista->lixeiras[i] != NULL) {
            printf("Posicao: %d | ID: %d, area base: %.2f, Raio %.2f, PI %.2f, Altura %.2f, Volume %.2f, Capacidade Armazenamento %.2f, Tipo: %s, Cor: %s, Disponibilidade: %c\n",
                   i, 
                   lista->lixeiras[i]->idLixeira,
                   lista->lixeiras[i]->areaBase, 
                   lista->lixeiras[i]->raio,
                   lista->lixeiras[i]->pi,
                   lista->lixeiras[i]->altura,
                   lista->lixeiras[i]->volume,
                   lista->lixeiras[i]->capacidadeArmazenamento,
                   lista->lixeiras[i]->tipo, 
                   lista->lixeiras[i]->cor,
                   lista->lixeiras[i]->disponibilidade);
        } else {
            printf("Posicao: %d esta vazia.\n", i);
        }
    }
}
/* Função para buscar a posicao de um elemento por id */
int buscarElementoPosicao(Lista* lista, int id) {
    for (int i = 0; i < lista->contadorElementosLista; i++) {
        if (lista->lixeiras[i]->idLixeira == id) {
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
void salvarDados(Lista* lista) {
    if (lista != NULL && lista->contadorElementosLista > 0) {
        FILE* arquivo = fopen("lista_lixeiras_apontador.txt", "w");
        if (arquivo == NULL) {
            printf("Erro ao abrir o arquivo para salvar a lista.\n");
            return;
        }

        // Escrevendo os dados da lista no arquivo //
        for (int i = 0; i < lista->contadorElementosLista; i++) {
            fprintf(arquivo, "ID: %d, area base: %.2f, Raio %.2f, PI %.2f, Altura %.2f, Volume %.2f, Capacidade Armazenamento %.2f, Tipo: %s, Cor: %s, Disponibilidade: %c\n", 
            lista->lixeiras[i]->idLixeira,
            lista->lixeiras[i]->areaBase,
            lista->lixeiras[i]->raio,
            lista->lixeiras[i]->pi,
            lista->lixeiras[i]->altura,
            lista->lixeiras[i]->volume,
            lista->lixeiras[i]->capacidadeArmazenamento, 
            lista->lixeiras[i]->tipo, 
            lista->lixeiras[i]->cor,
            lista->lixeiras[i]->disponibilidade);
        }

        fclose(arquivo);
        printf("Lista salva com sucesso!\n");
    } else {
        printf("A lista esta vazia ou nao foi criada.\n");
    }
}


/* Função para carregar os dados de um arquivo */
void carregarDados(Lista* lista) {
    FILE* arquivo = fopen("lista_lixeiras_apontador.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para carregar os dados!\n");
        return;
    }
    Lixeira lixeira;
    while (fscanf(arquivo, "%d %49s %49s", 
        &lixeira.idLixeira, 
        lixeira.tipo, 
        lixeira.cor) == 3) {
        printf("Lendo: ID=%d, Tipo=%s, Cor=%s\n", lixeira.idLixeira, lixeira.tipo, lixeira.cor);
        lista->contadorElementosLista++;
        imprimirElementos(lista); 
    }
    fclose(arquivo);
}

/* Função para excluir a lista */
void excluirLista(Lista* lista) {
    if (lista != NULL && lista->contadorElementosLista > 0) {
        // Liberando memória de cada lixeira, se necessário
        for (int i = 0; i < lista->contadorElementosLista; i++) {
            free(lista->lixeiras[i]);  // Libera a memória de cada lixeira
        }

        // Apos liberar as lixeiras zerar a lista //
        free(lista);
        printf("Lista excluida com sucesso!\n");
    } else {
        printf("Nao ha lista para excluir ou a lista esta vazia.\n");
    }
}

int main() {
    Lista* lista = criarLista();
    int opcao;
    int id;
    Lixeira* lixeira;

    do {
        printf("\nMenu:\n");
        printf("1. Criar Lista\n");
        printf("2. Inserir Elemento\n");
        printf("3. Inserir Elemento no Inicio\n");
        printf("4. Inserir Elemento por ID\n");
        printf("5. Remover Elemento\n");
        printf("6. Atualizar Elemento\n");
        printf("7. Imprimir Elementos\n");
        printf("8. Buscar Elemento\n");
        printf("9. Tamanho da Lista\n");
        printf("10. Salvar Dados\n");
        printf("11. Carregar Dados\n");
        printf("12. Excluir Lista\n");
        printf("13. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                lista = criarLista();
                printf("Lista criada!\n");
                break;
            case 2:
                lixeira = (Lixeira*)malloc(sizeof(Lixeira));
                 printf("Digite o ID da lixeira: ");
                scanf("%d", &lixeira->idLixeira);

                printf("Digite a area base da lixeira: ");
                scanf("%f", &lixeira->areaBase);

                printf("Digite o raio da lixeira: ");
                scanf("%f", &lixeira->raio);

                printf("Digite o valor de PI: ");
                scanf("%f", &lixeira->pi);

                printf("Digite a altura da lixeira: ");
                scanf("%f", &lixeira->altura);

                printf("Digite o volume da lixeira: ");
                scanf("%f", &lixeira->volume);

                printf("Digite a capacidade de armazenamento da lixeira: ");
                scanf("%f", &lixeira->capacidadeArmazenamento);

                printf("Digite o tipo da lixeira: ");
                scanf("%s", lixeira->tipo);

                printf("Digite a cor da lixeira: ");
                scanf("%s", lixeira->cor);

                printf("Digite a disponibilidade da lixeira (S/N): ");
                scanf(" %c", &lixeira->disponibilidade);
                inserirElemento(lista, lixeira);
                break;
            case 3:
                lixeira = (Lixeira*)malloc(sizeof(Lixeira));
                printf("Digite o ID da lixeira: ");
                scanf("%d", &lixeira->idLixeira);

                printf("Digite a area base da lixeira: ");
                scanf("%f", &lixeira->areaBase);

                printf("Digite o raio da lixeira: ");
                scanf("%f", &lixeira->raio);

                printf("Digite o valor de PI: ");
                scanf("%f", &lixeira->pi);

                printf("Digite a altura da lixeira: ");
                scanf("%f", &lixeira->altura);

                printf("Digite o volume da lixeira: ");
                scanf("%f", &lixeira->volume);

                printf("Digite a capacidade de armazenamento da lixeira: ");
                scanf("%f", &lixeira->capacidadeArmazenamento);

                printf("Digite o tipo da lixeira: ");
                scanf("%s", lixeira->tipo);

                printf("Digite a cor da lixeira: ");
                scanf("%s", lixeira->cor);

                printf("Digite a disponibilidade da lixeira (S/N): ");
                scanf(" %c", &lixeira->disponibilidade);
                inserirElementoInicio(lista, lixeira);
                break;
                case 4:  
                printf("Digite a posicao onde deseja inserir a lixeira: ");
                int posicao;
                scanf("%d", &posicao);
                lixeira = (Lixeira*)malloc(sizeof(Lixeira)); 
                printf("Digite o ID da lixeira: ");
                scanf("%d", &lixeira->idLixeira);

                printf("Digite a area base da lixeira: ");
                scanf("%f", &lixeira->areaBase);

                printf("Digite o raio da lixeira: ");
                scanf("%f", &lixeira->raio);

                printf("Digite o valor de PI: ");
                scanf("%f", &lixeira->pi);

                printf("Digite a altura da lixeira: ");
                scanf("%f", &lixeira->altura);

                printf("Digite o volume da lixeira: ");
                scanf("%f", &lixeira->volume);

                printf("Digite a capacidade de armazenamento da lixeira: ");
                scanf("%f", &lixeira->capacidadeArmazenamento);

                printf("Digite o tipo da lixeira: ");
                scanf("%s", lixeira->tipo);

                printf("Digite a cor da lixeira: ");
                scanf("%s", lixeira->cor);

                printf("Digite a disponibilidade da lixeira (S/N): ");
                scanf(" %c", &lixeira->disponibilidade);
                if (inserirElementoID(lista, posicao, lixeira)) {
                    printf("Lixeira inserida na posicao %d!\n", posicao);
                }
                break;
            case 5:
                printf("Digite o ID da lixeira a ser removida: ");
                scanf("%d", &id);
                if (removerElemento(lista, id)) {
                    printf("Lixeira removida!\n");
                } else {
                    printf("Lixeira não encontrada!\n");
                }
                break;
            case 6:
                printf("Digite o ID da lixeira a ser atualizada: ");
                scanf("%d", &id);

                // Alocar nova lixeira temporária
                lixeira = (Lixeira*)malloc(sizeof(Lixeira));
                printf("Digite o novo ID da lixeira: ");
                scanf("%d", &lixeira->idLixeira);

                printf("Digite a nova area base da lixeira: ");
                scanf("%f", &lixeira->areaBase);

                printf("Digite o novo raio da lixeira: ");
                scanf("%f", &lixeira->raio);

                printf("Digite o novo valor de PI: ");
                scanf("%f", &lixeira->pi);

                printf("Digite a nova altura da lixeira: ");
                scanf("%f", &lixeira->altura);

                printf("Digite o novo volume da lixeira: ");
                scanf("%f", &lixeira->volume);

                printf("Digite a nova capacidade de armazenamento da lixeira: ");
                scanf("%f", &lixeira->capacidadeArmazenamento);

                printf("Digite o novo tipo da lixeira: ");
                scanf("%s", lixeira->tipo);

                printf("Digite a nova cor da lixeira: ");
                scanf("%s", lixeira->cor);

                printf("Digite a nova disponibilidade da lixeira (S/N): ");
                scanf(" %c", &lixeira->disponibilidade);

                if (atualizarElemento(lista, id, lixeira)) {
                    printf("Lixeira ID %d atualizada com sucesso!\n", id);
                } 
                break;
            case 7:
                imprimirElementos(lista);
                break;
            case 8: {
                printf("Digite o ID da lixeira a ser buscada: ");
                scanf("%d", &id);

                int posicao = buscarElementoPosicao(lista, id); 

                if (posicao != -1) {
                    Lixeira* lixeira = lista->lixeiras[posicao];
                    printf("Lixeira ID: %d, Tipo: %s, Cor: %s, Posição: %d\n",
                        lixeira->idLixeira, lixeira->tipo, lixeira->cor, posicao); // caracteristicas principais das lixeiras para nao poluir a busca.
                } else {
                    printf("Lixeira nao foi encontrada!\n");
                }
                break;
            }
            case 9:
                printf("Tamanho da lista: %d\n", tamanhoLista(lista));
                break;
            case 10:
                salvarDados(lista);
                break;
            case 11:
                carregarDados(lista);
                printf("Dados carregados caso nenhum erro foi relatado!\n");
                break;
            case 12:
                excluirLista(lista);
                free(lista);
                break;
            case 13:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 13);

    return 0;
}
