/****************************************************************** 
 * Nome: Lista com vetores                                        *
 * Descricao: Implementacao de lista com uso de vetores (array).  *
 *            Esse codigo possui as principais operacoes da       *
 *            lista, como:                                        *
 *            criar lista,                                        *
 *            inserir elemento,                                   *
 *            remover elemento,                                   *
 *            buscar elemento,                                    *
 *            mostrar elementos,                                  *
 *            atualizar elementos,                                *
 *            excluir lista.                                      *
 * Autor: Ravi Jaeger                                            *
 * Ultima alteracao: 13/11/2024                                   *
 ******************************************************************/

/*Include das bibliotecas*/ 
#include <stdio.h>
#include <stdlib.h>

/*Definicao das constantes*/ 
#define TAM 5
#define PI 3.14

/*Definicao da estrutura: "Lixeira"*/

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

/*Definicao da estrutura da lista de elementos*/ 
typedef struct{
    int id;
    Lixeira *elementos; /* Array de Lixeira, alterado de int* para Lixeira*;*/
} Lista;

/*Funcoes implementadas*/
Lista* criarLista();
int inserirElemento(Lista*, Lixeira);
int inserirElementoID(Lista*, Lixeira, int);
int inserirElementoInicio(Lista*, int);
void imprimirElementos(Lista*);
int removerElemento(Lista*, int);
int atualizarElemento(Lista*, int, int);
int buscarElemento(Lista*, int);
int tamanhoLista(Lista *lista);
Lista* excluirLista(Lista*);
void carregarDados(Lista*);
void salvarDados(Lista*); 


/*funcao main*/
int main(){
    /*Ponteiro usado para a criacao da lista*/
    Lista *lista = NULL;

    printf("criando lista:\n");
    /*criacao da lista apos a verificacao da disponibiliade da lista*/
    lista = criarLista();
    
    /*checa se existem elementos existentes na lista e apresenta informacoes dos elementos da lista*/
    imprimirElementos(lista);

    /*Definicao dos tipos de lixeiras, dados em metros, kilos, reais. Disponibilidade de compra sim 's', nao 'n'*/
    Lixeira e1 = {1,0.79,0.50,PI,1.20,1.47,5,"Lixeira_Reciclavel_Organico", "Marrom", 30,'n'};
    Lixeira e2 = {2,0.32,0.33,PI,0.90,0.32,3,"Lixeira_Reciclavel_Plastico", "Vermelho", 63,'s'};
    Lixeira e3 = {3,0.72,0.47,PI,1.08,0.84,4,"Lixeira_Reciclavel_Metal", "Amarelo", 50,'s'};
    Lixeira e4 = {4,0.60,0.91,PI,1.20,1.04,6,"Lixeira_Reciclavel_Pilha_Bateria", "Branco", 20,'n'};
    Lixeira e5 = {5,0.53,0.45,PI,1.16,1.21,5,"Lixeira_Nao_Reciclavel", "Cinza", 10,'n'};
    
    /*atribuicao do exemplo de lixeira 'e', na lista*/
    inserirElemento(lista, e1);
    inserirElemento(lista, e2);
    inserirElemento(lista, e3);
    inserirElemento(lista, e4);
    inserirElemento(lista, e5);

    printf("elementos que serao impressos na lista:\n");
    /*imprime os elementos criados na lista*/
    imprimirElementos(lista);

    printf("mostrando o tamanho atual da lista:\n");
    /*mostra o tamanho da lista*/
    tamanhoLista(lista);
    printf("Tamanho da lista: %d\n", tamanhoLista(lista));

    printf("escolha um elemento para remover da lista\n");
    /*Remover elemetos da lista:*/
    removerElemento(lista, e4.idLixeira);

    printf("mostrando o tamanho atual da lista:\n");
    tamanhoLista(lista);
    printf("Tamanho da lista: %d\n", tamanhoLista(lista));

    printf("imprimindo elementos da lista nova:\n");
    /*Lista atualizada:*/
    imprimirElementos(lista);

    printf("mostrando o tamanho atual da lista:\n");
    tamanhoLista(lista);
    printf("Tamanho da lista: %d\n", tamanhoLista(lista));

    printf("busque elementos da lista:\n");
    /*buscando elemetnos da lista*/
    int busca = buscarElemento(lista, e3.idLixeira);
    if(busca != -1){
        printf("Elemento: %d\n",lista->elementos[busca]);
    }else{
        printf("Elemento nao encontrado\n");
    }


    printf("atualize ou altere um elemento criando um novo:\n");
    Lixeira e6 = {3,1.53,2.43,PI,4.45,3.51,12,"Lixeira_Reciclavel_Vidro", "Verde", 100,'s'};
    /*atualizando os elementos e imprimindo*/
    atualizarElemento(lista, e1.idLixeira, e6.idLixeira);
    imprimirElementos(lista);

    /*inserindo elemento na posicao*/
    inserirElementoInicio(lista, e1.idLixeira);
    imprimirElementos(lista);
    
    /*inserindo elemento pelo id.*/
    inserirElementoID(lista, e3, 2);
    imprimirElementos(lista);

    /* salvar dados em arquivo */
    salvarDados(lista);

    /* Carregar dados em arquivo */
    void carregarDados(lista);

    /*excluindo lista*/
    printf("a atual lista sera excluida:\n");
    lista = excluirLista(lista);
    imprimirElementos(lista);
    return 0;
}

/* Nome: salvarDados
 * Parametro: lista - ponteiro que possui o endereco da lista
 * Descricao: Funcao para salvar os dados das lixeiras em um arquivo
 */
void salvarDados(Lista *lista) {
    if (lista == NULL) {
        printf("A lista nao foi criada\n");
        return;
    }

    FILE *arquivo = fopen("lixeiras.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para escrita.\n");
        return;
    }

    /*carrega os dados salvos da lista no arquivo txt*/
    for (int i = 0; i < lista->id; ++i) {
        fprintf(arquivo, "ID: %d, Area Base: %.2f, Raio: %.2f, pi: %.2f, Altura: %.2f, Volume: %.2f, Capacidade de Armazenamento: %.2f, Tipo: %s, Cor: %s, Valor: %d, Disponibilidade: %c\n", 
            lista->elementos[i].idLixeira, 
            lista->elementos[i].areaBase, 
            lista->elementos[i].raio,
            lista->elementos[i].pi,  
            lista->elementos[i].altura, 
            lista->elementos[i].volume, 
            lista->elementos[i].capacidadeArmazenamento, 
            lista->elementos[i].tipo, 
            lista->elementos[i].cor, 
            lista->elementos[i].valor, 
            lista->elementos[i].disponibilidade);
    }

    fclose(arquivo);
    printf("Dados salvos com sucesso em lixeiras.txt\n");
}

/* Nome: salvarDados
 * Parametro: lista - ponteiro que possui o endereco da lista
 * Descricao: Funcao para salvar os dados das lixeiras em um arquivo
 */
void carregarDados(Lista *lista) {
    if (lista == NULL) {
        printf("A lista nao foi criada\n");
        return;
    }

    FILE *arquivo = fopen("lixeiras.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para escrita.\n");
        return;
    }

    /*carrega os dados salvos da lista no arquivo txt*/
    for (int i = 0; i < lista->id; ++i) {
        fprintf(arquivo, "ID: %d, Area Base: %.2f, Raio: %.2f, pi: %.2f, Altura: %.2f, Volume: %.2f, Capacidade de Armazenamento: %.2f, Tipo: %s, Cor: %s, Valor: %d, Disponibilidade: %c\n", 
            lista->elementos[i].idLixeira, 
            lista->elementos[i].areaBase, 
            lista->elementos[i].raio,
            lista->elementos[i].pi,  
            lista->elementos[i].altura, 
            lista->elementos[i].volume, 
            lista->elementos[i].capacidadeArmazenamento, 
            lista->elementos[i].tipo, 
            lista->elementos[i].cor, 
            lista->elementos[i].valor, 
            lista->elementos[i].disponibilidade);
    }

    fclose(arquivo);
    printf("Dados salvos com sucesso em lixeiras.txt\n");
}

/* Nome: atualizarElemento
 * Parametros: lista - ponteiro que possui o endereco lista
 *             busca - elemento que sera buscado na lista
 *             valor - novo valor do elemento que sera alterado 
 * Retorno: 1 - quando o valor e atualizado e 0 - caso contrario
 * Descricao: Funcao responsavel por atualizar um elemento
 *            da lista, caso o mesmo esteja na lista indicada
 */
int atualizarElemento(Lista *lista, int busca, int valor){
    int i;

    /*Verificando se a lista foi criada*/
    if(lista == NULL){
        printf("A lista nao foi criada\n");
        return 0;
    }
    /*percorrendo todos os elementos presentes na lista*/
    for(i = 0; i < lista->id; ++i){
        /*condicao que verifica se o elemento da lista e igual a busca*/
        if(lista->elementos[i].idLixeira == busca){
            /*atualizando o elemento*/
            lista->elementos[i].idLixeira = valor;
            return 1;
        }
    }
    return 0;
}


/* Nome: buscarElemento
 * Parametro: lista - ponteiro que possui o endereco lista
 *            valor - elemento que sera buscado na lista
 * Retorno: o indice do elemento encontrado, -1 caso contrario
 * Descricao: Funcao criada para buscar um elemento na lista
 */
int buscarElemento(Lista *lista, int valor){
    int i;

    /*Verificando se a lista foi criada*/
    if(lista == NULL){
        printf("A lista nao foi criada\n");
        return 0;
    }

    /*Percorrendo todos os elementos da lista*/
    for(i = 0; i < lista->id; ++i){
        /*Verificando se o elemento atual e igual ao valor buscado*/
        if(lista->elementos[i].idLixeira == valor){
            return i;
        }
    }

    /*Retorna -1 caso nao encontre o valor desejado*/
    return -1;
}


/* Nome: criarLista
 * Parametro: void 
 * Retorno: endereco do espaco de memoria reservado pelo malloc
 * Descricao: Funcao responsavel pela criacao da lista e inicializacao
 *            do campo id e alocacao do vetor de elementos
 */
Lista* criarLista(){
    /*solicitando espaco para a lista*/
    Lista *nova = (Lista*)malloc(sizeof(Lista));

    /*Verificando se o espaco foi resevado*/
    if(nova == NULL){
        printf("Nao tem espaco\n");
        return NULL;
    }

    /*Preparando os dados iniciais da lista*/
    nova->id = 0; 
    nova->elementos = (Lixeira*)malloc(TAM * sizeof(Lixeira)); // Alterado para alocar espaço para Lixeira
    
    /*Verificando se o espaco foi resevado*/
    if(nova->elementos == NULL){
        printf("Nao tem espaco\n");
        free(nova); //liberando o espaco de lista
        return NULL;
    }

    /*Retonando o espaco resevado*/
    return nova;
}


/* Nome: excluirLista
 * Parametro: lista - ponteiro que possui o endereco lista
 * Retorno: NULL para indicar que a lista foi excluida
 * Descricao: Funcao responsavel pela exclusao da lista
 */
Lista* excluirLista(Lista *lista){
    /*Verificando se a lista foi criada*/
    if(lista == NULL){
        printf("A lista nao foi criada\n");
        return NULL;
    }

    /*Liberando o espaco que foi reservado para o vetor elementos*/
    free(lista->elementos);
    /*Liberando o espaco que foi reservado para a lista*/
    free(lista);
    return NULL;
}


/* Nome: imprimirElementos
 * Parametro: lista - ponteiro que possui o endereco lista
 * Retorno: void
 * Descricao: Funcao criada para apresentar todos elementos presentes na lista
 */
void imprimirElementos(Lista *lista){
    int i;

    if(lista == NULL){
        printf("A lista nao foi criada\n");
        return;
    }

    if(lista->id == 0){
        printf("Lista vazia\n");
        return;
    }

    for(i = 0; i < lista->id; ++i){
        printf("ID: %d, Area Base: %.2f, Raio: %.2f, pi: %0.2f Altura: %.2f, Volume: %.2f, Capacidade de Armazenamento: %.2f, Tipo: %s, Cor: %s, Valor: %d, Disponibilidade: %c\n", 
            lista->elementos[i].idLixeira, 
            lista->elementos[i].areaBase, 
            lista->elementos[i].raio,
            lista->elementos[i].pi,  
            lista->elementos[i].altura, 
            lista->elementos[i].volume, 
            lista->elementos[i].capacidadeArmazenamento, 
            lista->elementos[i].tipo, 
            lista->elementos[i].cor, 
            lista->elementos[i].valor, 
            lista->elementos[i].disponibilidade);
    }
}

/* Nome: inserirElemento
 * Parametros: lista - ponteiro que possui o endereco lista
 *             valor - elemento que sera adicionado na lista
 * Retorno: 1 se o elemento foi adicionado, 0 - caso contrario
 * Descricao: Funcao criada para inserir um elemento no final da lista
 */
int inserirElemento(Lista *lista, Lixeira lixeira){
    if(lista == NULL){
        printf("A lista nao foi criada\n");
        return 0;
    }
    
    if (lista->id < TAM) {
        lista->elementos[lista->id] = lixeira;  // Insere a estrutura Lixeira
        ++(lista->id);
    } else {
        printf("Espaco esgotado\n");
        return 0;
    }

    return 1;
}


/* Nome: inserirElementoID
 * Parametros: lista - ponteiro que possui o endereco lista
 *             valor - elemento que sera adicionado na lista
 *             posicao - posicao que o elemento sera adicionado na lista
 * Retorno: 1 se o elemento foi adicionado, 0 - caso contrario
 * Descricao: Funcao criada para inserir um elemento na posicao indicada na lista
 */
int inserirElementoID(Lista *lista,Lixeira lixeira, int posicao){
    int i;

    /*Verificando se a lista foi criada*/
    if(lista == NULL){
        printf("A lista nao foi criada\n");
        return 0;
    }

    /*Verificando se existe espaco para inserir mais um elemento na lista*/
    if(lista->id < TAM){
         /*Verificando se a posicao esta dentro do intervalo permitido*/
        if(posicao < lista->id){
            /*Deslocando os elementos apos posicao para o final da lista*/
            for(i = lista->id; i > posicao; --i){
                lista->elementos[i] = lista->elementos[i-1];
            }
            /*Inserindo o elemento na posicao indicada da lista*/
            lista->elementos[posicao] = lixeira;
            /*Atualizando a quantidade de elementos da lista*/
            ++(lista->id);
        }else{
            printf("Posicao fora o intervalo permitido\n");
        }
    }else{
        printf("Espaco esgotado\n");
        return 0;
    }

    return 1;
}


/* Nome: inserirElementoInicio
 * Parametros: lista - ponteiro que possui o endereco lista
 *             valor - elemento que sera adicionado na lista
 * Retorno: 1 se o elemento foi adicionado, 0 - caso contrario
 * Descricao: Funcao criada para inserir um elemento no inicio da lista
 */
int inserirElementoInicio(Lista *lista, int valor){
    int i;

    /*Verificando se a lista foi criada*/
    if(lista == NULL){
        printf("A lista nao foi criada\n");
        return 0;
    }

    /*Verificando se existe espaco para inserir mais um elemento na lista*/
    if(lista->id < TAM){
        /*Deslocando todos os elementos para o final da lista*/
        for(i = lista->id; i > 0; --i){
            lista->elementos[i] = lista->elementos[i-1];
        }
        /*Inserindo o elemento na primeira posicao da lista*/
        lista->elementos[0].idLixeira = valor;
        /*Atualizando a quantidade de elementos da lista*/
        ++(lista->id);
    }else{
        printf("Espaco esgotado\n");
        return 0;
    }

    return 1;
}


/* Nome: removerElemento
 * Parametro: lista - ponteiro que possui o endereco lista
 *            valor - elemento que sera removido da lista
 * Retorno: 1 se o elemento foi removido, 0 - caso contrario
 * Descricao: Funcao criada para remover um elemento da lista
 */
int removerElemento(Lista *lista, int valor){
    int i, j;

    /*Verificando se a lista foi criada*/
    if(lista == NULL){
        printf("A lista nao foi criada\n");
        return 0;
    }

    /*Percorre todos os elementos da lista*/
    for(i = 0; i < lista->id; ++i){
        /*Verificando se o elemento atual e igual ao valor que sera removido*/
        if(lista->elementos[i].idLixeira == valor){
            /*Deslocando os elementos apos posicao do elemento que sera removido da lista*/
            for(j = i; j < lista->id-1; ++j){
                lista->elementos[j] = lista->elementos[j+1];
            }
            /*Atualizando a quantidade de elementos da lista*/
            --(lista->id);
            return 1;
        }
    }
    
    return 0;
}

/* Nome: tamanhoLista
 * Parametro: lista - ponteiro que possui o endereco lista
 * Retorno: lista->id
 * Descricao: Funcao criada para informar o tamanho da lista
 */
int tamanhoLista(Lista *lista) {
    if (lista == NULL) {
        printf("A lista nao foi criada\n");
        return 0;
    }
    return lista->id;
}
