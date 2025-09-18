/****************************************************************** 
 Autor: Ravi Jaeger                                            
 ******************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct lista Lista;
typedef struct listaNo ListaNo;

struct lista {
    ListaNo *prim;
    ListaNo *ult;
};

struct listaNo{
    int idLixeira;
    float areaBase;
    float raio;
    float pi;
    float altura;
    float volume;
    float capacidadeArmazenamento;
    char tipo[80];
    char cor[40];
    char disponibilidade;
    ListaNo *prox;
    ListaNo *ant;
};

Lista* criarLista(){
    /*solicitando espaco para a lista*/
    Lista *nova = (Lista*)malloc(sizeof(Lista));
    
    /*Verificando se o espaco foi resevado*/
    if(nova == NULL){
        printf("Sem espaco\n");
        return NULL;
    }
    /*Preparando os dados iniciais da lista*/
    nova->prim = NULL;
    nova->ult = NULL;

    /*Retonando o espaco reservado*/
    return nova;
}

/*insere o elemento no final da lista*/
int inserirElemento(Lista *lista, ListaNo atributos) {
    ListaNo *nova = (ListaNo*) malloc(sizeof(ListaNo));

    if (nova == NULL) {
        printf("Sem espaco\n");
        return 0;
    }

    *nova = atributos;  // Copiando os dados para o novo no //
    nova->prox = NULL;
    nova->ant = NULL;

    if (lista->prim == NULL) {
        lista->prim = nova;
        lista->ult = nova; // Definindo o novo no como o ultimo //
        return 1;
    }

    ListaNo *p;
    for (p = lista->prim; p->prox != NULL; p = p->prox);

    p->prox = nova;
    nova->ant = p;

    return 1;
}

/* insere o elemento no início da lista */
int inserirElementoInicio(Lista *lista, ListaNo atributos) {
    ListaNo *nova = (ListaNo*) malloc(sizeof(ListaNo));

    if (nova == NULL) {
        printf("Sem espaço\n");
        return 0;
    }

    *nova = atributos;  // Copiando os dados para o novo no //
    nova->prox = lista->prim;  // O proximo do novo no sera o primeiro da lista //
    nova->ant = NULL;  // no anterio vira null para o primeiro no //

    if (lista->prim != NULL) {
        lista->prim->ant = nova;  // O antigo primeiro no tera o novo no como anterior //
    }

    lista->prim = nova;  // Atualizando o primeiro no da lista //

    if (lista->ult == NULL) {
        lista->ult = nova;  // Se a lista estava vazia, o novo no sera o utltimo tambem //
    }

    return 1;
}

/* insere o elemento na posição indicada da lista */
int inserirElementoID(Lista *lista, int posicao, ListaNo atributos) {
    if (posicao < 0 || posicao > tamanhoLista(lista)) {
        printf("Posicao invalida!\n");
        return 0; 
    }

    ListaNo *nova = (ListaNo*) malloc(sizeof(ListaNo));
    if (nova == NULL) {
        printf("Sem espaco\n");
        return 0;
    }

    *nova = atributos;  // passando os dados para o novo no //
    nova->prox = NULL;
    nova->ant = NULL;

    if (posicao == 0) { 
        inserirElementoInicio(lista, atributos);
        return 1;
    }

    ListaNo *p;
    int i = 0;

    for (p = lista->prim; p != NULL && i < posicao - 1; p = p->prox) {
        i++;
    }

    if (p == NULL) {
        printf("Posicao invalida!\n");
        return 0;  
    }

    nova->prox = p->prox;
    if (p->prox != NULL) {
        p->prox->ant = nova;
    }
    p->prox = nova;
    nova->ant = p;

    return 1;
}


/* remove o elemento da lista com o id especificado */
int removerElemento(Lista *lista, int idLixeira) {
    ListaNo *p = lista->prim;

    /* Verificando se a lista esta vazia */
    if (p == NULL) {
        printf("A lista esta vazia\n");
        return 0;
    }

    /* Percorrendo a lista para encontrar o nó com o id correspondente */
    while (p != NULL && p->idLixeira != idLixeira) {
        p = p->prox;
    }

    if (p == NULL) {
        printf("Elemento nao encontrado\n");
        return 0;
    }

    /* Se o no removido for o primeiro */
    if (p == lista->prim) {
        lista->prim = p->prox;
        if (lista->prim != NULL) {
            lista->prim->ant = NULL;  // Se houver mais elementos, o novo primeiro deve ter ant = NULL (manter a logica da fila) //
        }
    } else {
        p->ant->prox = p->prox;
    }

    /* Se o no a ser removido for o ultimo */
    if (p == lista->ult) {
        lista->ult = p->ant;
        if (lista->ult != NULL) {
            lista->ult->prox = NULL;  // Se houver mais elementos, o novo ultimo deve ter prox = NULL (manter a logica da fila) //
        }
    } else {
        p->prox->ant = p->ant;
    }

    free(p);  
    return 1;
}

/* Atualiza os dados de um elemento na lista com o idLixeira especificado */
int atualizarElemento(Lista *lista, int idLixeira, ListaNo novaLixeira) {
    ListaNo *p;

    if (lista == NULL) {
        printf("A lista nao foi criada!\n");
        return 0;
    }

    if (lista->prim == NULL) {
        printf("A lista esta vazia!\n");
        return 0;
    }

    /* Percorrendo a lista para encontrar o nó com o idLixeira */
    for (p = lista->prim; p != NULL; p = p->prox) {
        if (p->idLixeira == idLixeira) {
            *p = novaLixeira;  // Atualizando os dados do no //
            return 1;  
        }
    }

    printf("Elemento com idLixeira %d nao encontrado!\n", idLixeira);
    return 0;  
}

void imprimirElementos(Lista *lista) {
    if (lista == NULL) {
        printf("A lista nao foi criada!\n");
        return;
    }

    if (lista->prim == NULL) {
        printf("A lista esta vazia!\n");
        return;
    }

    ListaNo *p;
    for (p = lista->prim; p != NULL; p = p->prox) {
        printf("ID Lixeira: %d\n", p->idLixeira);
        printf("Area Base: %.2f\n", p->areaBase);
        printf("Raio: %.2f\n", p->raio);
        printf("Pi: %.2f\n", p->pi);
        printf("Altura: %.2f\n", p->altura);
        printf("Volume: %.2f\n", p->volume);
        printf("Capacidade de Armazenamento: %.2f\n", p->capacidadeArmazenamento);
        printf("Tipo: %s\n", p->tipo);
        printf("Cor: %s\n", p->cor);
        printf("Disponibilidade: %c\n", p->disponibilidade);
        printf("-------------------------\n");
    }
}

int buscarElementoPosicao(Lista *lista, int idLixeira) {
    if (lista == NULL) {
        printf("A lista nao foi criada!\n");
        return -1; 
    }

    if (lista->prim == NULL) {
        printf("A lista esta vazia!\n");
        return -1; 
    }

    ListaNo *p;
    int posicao = 0;
    for (p = lista->prim; p != NULL; p = p->prox) {
        if (p->idLixeira == idLixeira) {
            return posicao;  
        }
        posicao++;
    }

    printf("Elemento com ID %d nao encontrado!\n", idLixeira);
    return -1;  
}

int tamanhoLista(Lista *lista) {
    if (lista == NULL) {
        printf("A lista nao foi criada!\n");
        return -1; 
    }

    if (lista->prim == NULL) {
        printf("A lista esta vazia!\n");
        return 0; 
    }

    int tamanho = 0;
    ListaNo *p;
    for (p = lista->prim; p != NULL; p = p->prox) {
        tamanho++;  
    }

    return tamanho;  
}

void listarElementosOrdemInversa(Lista *lista) {
    if (lista == NULL) {
        printf("A lista nao foi criada!\n");
        return;
    }

    if (lista->prim == NULL) {
        printf("A lista esta vazia!\n");
        return;
    }

    ListaNo *p;
    
    // Encontrar o ultimo elemento //
    for (p = lista->ult; p != NULL; p = p->ant) {
        printf("ID Lixeira: %d\n", p->idLixeira);
        printf("Area Base: %.2f\n", p->areaBase);
        printf("Raio: %.2f\n", p->raio);
        printf("Pi: %.2f\n", p->pi);
        printf("Altura: %.2f\n", p->altura);
        printf("Volume: %.2f\n", p->volume);
        printf("Capacidade Armazenamento: %.2f\n", p->capacidadeArmazenamento);
        printf("Tipo: %s\n", p->tipo);
        printf("Cor: %s\n", p->cor);
        printf("Disponibilidade: %c\n", p->disponibilidade);
        printf("----------------------------------------\n");
    }
}

void excluirLista(Lista* lista) {
    if (lista == NULL) {
        printf("A lista nao foi criada!\n");
        return;
    }

    ListaNo* atual = lista->prim;
    ListaNo* prox;

    /* Liberar todos os nos da lista */
    while (atual != NULL) {
        prox = atual->prox;
        free(atual);
        atual = prox;
    }

    /* resetar os ponteiros da lista */
    lista->prim = NULL;
    lista->ult = NULL;

    printf("Lista foi excluida com sucesso!\n");
}

int salvarDados(Lista *lista, const char *nomeArquivo) {
    if (lista == NULL) {
        printf("A lista nao foi criada!\n");
        return 0;
    }

    FILE *arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para escrita!\n");
        return 0;
    }

    ListaNo *p = lista->prim;
    while (p != NULL) {
        fprintf(arquivo, "ID: %d, area base: %.2f, Raio %.2f, PI %.2f, Altura %.2f, Volume %.2f, Capacidade Armazenamento %.2f, Tipo: %s, Cor: %s, Disponibilidade: %c\n", 
                p->idLixeira, p->areaBase, p->raio, p->pi, p->altura, 
                p->volume, p->capacidadeArmazenamento, p->tipo, p->cor, 
                p->disponibilidade);
        p = p->prox;
    }

    fclose(arquivo);
    printf("Dados salvos com sucesso em %s!\n", nomeArquivo);
    return 1;
}

void carregarDados(Lista* lista, const char* nomeArquivo) {
    if (lista == NULL) {
        printf("A lista nao foi criada!\n");
        return;
    }

    FILE* arquivo = fopen(nomeArquivo, "r");  // Abre o arquivo para leitura
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para carregar os dados.\n");
        return;
    }

    ListaNo lixeira;

    while (fscanf(arquivo, "%d %f %f %f %f %f %f %s %s %c\n",
                  &lixeira.idLixeira,
                  &lixeira.areaBase,
                  &lixeira.raio,
                  &lixeira.pi,
                  &lixeira.altura,
                  &lixeira.volume,
                  &lixeira.capacidadeArmazenamento,
                  lixeira.tipo,
                  lixeira.cor,
                  &lixeira.disponibilidade) != EOF) {
        
    
        if (!inserirElemento(lista, lixeira)) {
            printf("Erro ao inserir elemento na lista.\n");
            break;
        }
    }

    fclose(arquivo);  
    printf("Dados carregados com sucesso.\n");
}

int main() {
    Lista* lista = criarLista();
    int opcao;
    ListaNo lixeira;
    int idLixeira, posicao;

    do {
        printf("\nMenu Interativo:\n");
        printf("1. Inserir Lixeira no Final\n");
        printf("2. Inserir Lixeira no Início\n");
        printf("3. Inserir Lixeira em Posicao Específica\n");
        printf("4. Remover Lixeira\n");
        printf("5. Atualizar Lixeira\n");
        printf("6. Imprimir Elementos\n");
        printf("7. Buscar Elemento por ID\n");
        printf("8. Tamanho da Lista\n");
        printf("9. Listar Elementos em Ordem Inversa\n");
        printf("10. Excluir Lista\n");
        printf("11. Salvar Dados\n");
        printf("12. Carregar Dados\n");
        printf("13. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {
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
                inserirElemento(lista, lixeira);
                break;
            case 2:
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
                inserirElementoInicio(lista, lixeira);
                break;
            case 3:

             printf("Digite a posicao onde deseja inserir o elemento: ");
                scanf("%d", &posicao);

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
                inserirElementoID(lista, posicao, lixeira);
                break;
            case 4:
                printf("\nInforme o id da lixeira para remover: ");
                scanf("%d", &idLixeira);
                removerElemento(lista, idLixeira);
                break;
            case 5:
                printf("\nInforme o id da lixeira a ser atualizada: ");
                scanf("%d", &idLixeira);
                printf("Digite o novo ID da lixeira: ");
                scanf("%d", &lixeira.idLixeira);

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
                atualizarElemento(lista, idLixeira, lixeira);
                break;
            case 6:
                imprimirElementos(lista);
                break;
            case 7:
                printf("\nInforme o id da lixeira para buscar: ");
                scanf("%d", &idLixeira);
                buscarElementoPosicao(lista, idLixeira);
                break;
            case 8:
                printf("\nTamanho da lista: %d\n", tamanhoLista(lista));
                break;
            case 9:
                listarElementosOrdemInversa(lista);
                break;
            case 10:
                excluirLista(lista);
                break;
            case 11:
                salvarDados(lista, "lista_lixeiras_encadeado.txt");
                break;
            case 12:
                carregarDados(lista, "lista_lixeiras_encadeado.txt");
                break;
            case 13:
                printf("\nSaindo do programa...\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while (opcao != 13);

    return 0;
}
