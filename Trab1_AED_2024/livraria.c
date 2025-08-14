#include <stdio.h>
#include <stdlib.h>
#include "livraria.h"

//Descrição: Função para escrever o cabeçalho no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), cabecalho* cab (ponteiro para o cabeçalho).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para escrita, o cabeçalho deve ser válido.
//Pós-condição: O cabeçalho é escrito no início do arquivo.
void escrever_cab(FILE* arq, cabecalho* cab){
    fseek(arq, 0, SEEK_SET);
    //SEEK_SET: Começo do arquivo
    fwrite(cab, sizeof(cabecalho), 1, arq);
    //Escreve no arquivo
}

//Descrição: Função para ler o cabeçalho do arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo).
//Saida: Ponteiro para o cabeçalho lido.
//Pré-condição: O arquivo deve estar aberto para leitura.
//Pós-condição: O cabeçalho é lido do início do arquivo.
cabecalho* ler_cab(FILE* arq){
    cabecalho* cab = (cabecalho*) malloc(sizeof(cabecalho));
    fseek(arq, 0, SEEK_SET);
    fread(cab, sizeof(cabecalho), 1, arq);
    //faz a leitura dos dados do arq e armazena no espaço apontado pelo ponteiro cab
    return cab;
}

//Descrição: Função para ler um livro de uma posição específica no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), int pos (posição do livro no arquivo).
//Saida: Ponteiro para o livro lido.
//Pré-condição: O arquivo deve estar aberto para leitura, a posição deve ser válida.
//Pós-condição: O livro é lido da posição especificada no arquivo.
livro* ler_livro(FILE* arq, int pos){
    livro* book = (livro*)malloc(sizeof(livro));
    fseek(arq, sizeof(cabecalho)+sizeof(livro)*pos, SEEK_SET);
    fread(book, sizeof(livro), 1, arq);
    return book;
}

//Descrição: Função para escrever um livro em uma posição específica no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), livro* cont (ponteiro para o livro), int pos (posição no arquivo).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para escrita, a posição deve ser válida, o livro deve ser válido.
//Pós-condição: O livro é escrito na posição especificada no arquivo.
void escrever_livro(FILE* arq, livro* cont, int pos){
    fseek(arq, sizeof(cabecalho)+sizeof(livro)*pos, SEEK_SET);
    fwrite(cont, sizeof(livro), 1, arq);
}

//Descrição: Função para buscar a posição disponível para inserir um livro no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), cabecalho* cab (ponteiro para o cabeçalho).
//Saida: Posição disponível para inserir o livro.
//Pré-condição: O arquivo deve estar aberto para leitura e escrita, o cabeçalho deve ser válido.
//Pós-condição: A posição disponível é retornada.
int buscar_pos_disp(FILE* arq, cabecalho* cab){ 
    int pos;
    if(cab->pos_livre!=-1){
        pos = cab->pos_livre;
        livro* aux = ler_livro(arq, pos);
        cab->pos_livre = aux->pos_prox;
        free(aux);
        aux = NULL;
    }
    else{
        pos = cab->pos_topo;
        cab->pos_topo++;
    }

    return pos;
}

//Descrição: Função para criar um novo nó de livro.
//Entrada: int codigo, char* titulo, char* autor, char* editora, int edicao, int ano, float preco, int estoque.
//Saida: Ponteiro para o livro criado.
//Pré-condição: Os parâmetros devem ser válidos.
//Pós-condição: Um novo livro é criado e retornado.
livro* criar_no_livro(int codigo, char* titulo, char* autor, char* editora, int edicao, int ano, float preco, int estoque){
    livro* book = (livro*)malloc(sizeof(livro));
    book->codigo = codigo;
    strcpy(book->titulo, titulo);
    strcpy(book->autor, autor);
    strcpy(book->editora, editora);
    book->edicao = edicao;
    book->ano = ano;
    book->preco = preco;
    book->estoque = estoque;
    book->pos_prox = -1;

    return book;
}

//Descrição: Função para abrir um arquivo.
//Entrada: char* str (nome do arquivo).
//Saida: Ponteiro para o arquivo aberto.
//Pré-condição: O nome do arquivo deve ser válido.
//Pós-condição: O arquivo é aberto para leitura e escrita.
FILE* open_arq(char* str){
    FILE* arq = fopen(str, "r+b");
    if(arq==NULL){
        arq = fopen(str, "w+b");
        cabecalho* cab = (cabecalho*) malloc(sizeof(cabecalho));
        cab->pos_cabeca = -1;
        cab->pos_livre = -1;
        cab->pos_topo = 0;
        cab->qtd_de_livros = 0;
        escrever_cab(arq, cab);
        free(cab);
    }
    return arq;
}

//Descrição: Função para cadastrar um livro no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), int codigo, char* titulo, char* autor, char* editora, int edicao, int ano, float preco, int estoque.
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura e escrita, os parâmetros devem ser válidos.
//Pós-condição: O livro é cadastrado no arquivo.
void cadastrar_livro(FILE* arq, int codigo, char* titulo, char* autor, char* editora, int edicao, int ano, float preco, int estoque){
    cabecalho* cab = ler_cab(arq);
    livro* book = criar_no_livro(codigo, titulo, autor, editora, edicao, ano, preco, estoque), *ant, *aux;
    int pos_atual = buscar_pos_disp(arq, cab), pos_ant, pos_prox;

    
    if(cab->pos_cabeca == -1) cab->pos_cabeca = pos_atual;
    else{
        pos_ant = -1;
        pos_prox = cab->pos_cabeca;

        while(pos_prox!= -1){
            aux = ler_livro(arq, pos_prox);
            if(book->codigo < aux->codigo){
                free(aux);
                aux = NULL;
                break;
            }
            pos_ant = pos_prox;
            pos_prox = aux->pos_prox;
            free(aux);
            aux = NULL;
        }
        book->pos_prox = pos_prox;
        if(pos_ant != -1){
            ant = ler_livro(arq, pos_ant);
            ant->pos_prox = pos_atual;
            escrever_livro(arq, ant, pos_ant);
            free(ant);
        }
        else cab->pos_cabeca = pos_atual;
    }
    cab->qtd_de_livros += 1;
    escrever_livro(arq, book, pos_atual);
    free(book);

    escrever_cab(arq, cab);
    free(cab);
}

//Descrição: Função para remover um livro do arquivo a partir do código do livro.
//Entrada: FILE* arq (ponteiro para o arquivo), int codigo (código do livro).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura e escrita, o código deve ser válido.
//Pós-condição: O livro é removido do arquivo.
void remover_livro(FILE* arq, int codigo){
    cabecalho* cab = ler_cab(arq);
    livro* aux, *ant;
    int pos_atual, pos_ant, pos_prox;

    pos_ant = -1;
    pos_atual = cab->pos_cabeca;

    while(pos_atual != -1){
        aux = ler_livro(arq, pos_atual);
        if(aux == NULL || (aux->codigo == codigo)){
            if(aux != NULL) free(aux);
            aux = NULL;
            break;
        }
        pos_ant = pos_atual;
        pos_atual = aux->pos_prox;
        free(aux);
        aux = NULL;
    }
    if(pos_atual != -1){
        aux = ler_livro(arq, pos_atual);
        pos_prox = aux->pos_prox;
        if(pos_ant != -1){
            ant = ler_livro(arq, pos_ant);
            ant->pos_prox = pos_prox;
            escrever_livro(arq, ant, pos_ant);
            free(ant);
        }
        else cab->pos_cabeca = pos_prox;

        aux->pos_prox = cab->pos_livre;
        cab->pos_livre = pos_atual;
        escrever_livro(arq, aux, pos_atual);
        free(aux);
    }
    
    cab->qtd_de_livros -= 1;
    escrever_cab(arq, cab);
    free(cab);
}

//Descrição: Imprime os dados de um livro específico baseado no código fornecido.
//Entrada: FILE* arq (ponteiro para o arquivo), int codigo (código do livro).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura, o código deve ser válido.
//Pós-condição: Os dados do livro especificado são impressos no console.
void imprimir_dados_do_livro(FILE* arq, int codigo){
    cabecalho* cab = ler_cab(arq);
    int pos_prox = cab->pos_cabeca;
    livro* aux = NULL;
    int x = -1;

    while(pos_prox != -1 && x <= codigo){
        aux = ler_livro(arq, pos_prox);
        x = aux->codigo;

        if(codigo == aux->codigo)   printf("CODIGO DO LIVRO: %d\nTITULO: %s\nAUTOR: %s\nEDITORA: %s\nEDICAO: %d\nANO: %d\nPRECO: %.2f\nESTOQUE: %d\n\n", aux->codigo, aux->titulo, aux->autor, aux->editora, aux->edicao, aux->ano, aux->preco, aux->estoque);
        pos_prox = aux->pos_prox;
        free(aux);
        aux = NULL;
    }
    free(cab);
}

//Descrição: Lista todos os livros no arquivo com informações limitadas.
//Entrada: FILE* arq (ponteiro para o arquivo).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura.
//Pós-condição: Todos os livros no arquivo são listados no console com informações limitadas.
void listar_todos_os_livros(FILE* arq){
    cabecalho* cab = ler_cab(arq);
    int pos_prox = cab->pos_cabeca;
    livro* aux = (livro*)malloc(sizeof(livro));

    while(pos_prox != -1){
        aux = ler_livro(arq, pos_prox);
        printf("CODIGO: %d\nTITULO: %s\nAUTOR: %s\nQUANTIDADE EM ESTOQUE: %d\n\n", aux->codigo, aux->titulo, aux->autor, aux->estoque);
        pos_prox = aux->pos_prox;
        free(aux);
        aux = NULL;
    }
    free(cab);
}

//Descrição: Imprime os títulos dos livros de um autor específico.
//Entrada: FILE* arq (ponteiro para o arquivo), char* autor (nome do autor).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura, o nome do autor deve ser válido.
//Pós-condição: Os títulos dos livros do autor especificado são impressos no console.
void imprimir_por_autor(FILE* arq, char* autor){
    cabecalho* cab = ler_cab(arq);
    int pos_prox = cab->pos_cabeca;
    livro* aux = NULL;

    while (pos_prox != -1){
        aux = ler_livro(arq, pos_prox);
        if(strcmp(aux->autor, autor) == 0) printf("TITULO: %s\n", aux->titulo);
        pos_prox = aux->pos_prox;
        free(aux);
        aux = NULL;
    }
    free(cab);
}

//Descrição: Imprime os dados de um livro específico baseado no título fornecido.
//Entrada: FILE* arq (ponteiro para o arquivo), char* titulo (título do livro).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura, o título deve ser válido.
//Pós-condição: Os dados do livro especificado são impressos no console.
void imprimir_por_titulo(FILE* arq, char* titulo){
    cabecalho* cab = ler_cab(arq);
    int pos_prox = cab->pos_cabeca;
    livro* aux = NULL;

    while (pos_prox != -1){
        aux = ler_livro(arq, pos_prox);
        if(strcmp(aux->titulo, titulo) == 0) printf("CODIGO DO LIVRO: %d\nTITULO: %s\nAUTOR: %s\nEDITORA: %s\nEDICAO: %d\nANO: %d\nPRECO: %.2f\nESTOQUE: %d\n\n", aux->codigo, aux->titulo, aux->autor, aux->editora, aux->edicao, aux->ano, aux->preco, aux->estoque);
        pos_prox = aux->pos_prox;
        free(aux);
        aux = NULL;
    }
    free(cab);
}

//Descrição: Imprime o cálculo total de livros registrados.
//Entrada: FILE* arq (ponteiro para o arquivo).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura.
//Pós-condição: O total de livros registrados é impresso no console.
void imprimir_calculo_total(FILE* arq){
    cabecalho* cab = ler_cab(arq);
    if(cab->qtd_de_livros >= 0) printf("CALCULO TOTAL DE LIVROS: %d\n", cab->qtd_de_livros);
    free(cab);
}

//Descrição: Adiciona uma posição livre no cabeçalho.
//Entrada: FILE* arq (ponteiro para o arquivo), int pos_livre (posição livre a ser adicionada).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura e escrita, a posição livre deve ser válida.
//Pós-condição: A posição livre é adicionada ao cabeçalho.
void adicionar_pos_livre(FILE* arq, int pos_livre){
    cabecalho* cab = ler_cab(arq);
    livro* book = ler_livro(arq, pos_livre);
    book->pos_prox = cab->pos_livre;
    cab->pos_livre = pos_livre;
    escrever_livro(arq, book, pos_livre);
    free(book);

    escrever_cab(arq, cab);
    free(cab);
}

//Descrição: Imprime as posições dos registros livres no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura.
//Pós-condição: As posições dos registros livres são impressas no console.
void imprimir_registros_livres(FILE* arq){
    cabecalho* cab = ler_cab(arq);

    if(cab->pos_topo == -1){
        printf("Arquivo vazio\n");
        free(cab);
        return;
    }

    int pos_livre = cab->pos_livre;
    printf("Posicoes de registros livres: ");

    while(pos_livre != -1){
        printf("%d ", pos_livre);
        livro* book = ler_livro(arq, pos_livre);
        pos_livre = book->pos_prox;
        free(book);
    }
    free(cab);
}