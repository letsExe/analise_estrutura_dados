#ifndef lISTA_H
#define LISTA_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 256

typedef struct livro{
    int codigo;
    char titulo[151];
    char autor[201];
    char editora[51];
    int edicao;
    int ano;
    float preco;
    int estoque;
    int pos_prox;
} livro;

typedef struct cabecalho{
    int pos_cabeca; 
    int pos_topo;   
    int pos_livre;  
    int qtd_de_livros;
} cabecalho;

typedef struct {
    char cod[MAX];
    char titulo[MAX];
    char autor[MAX];
    char edtr[MAX];
    char edc[MAX];
    char ano[MAX];
    char preco[MAX];
    char estoque[MAX];
}aux_livro;

//Descrição: Função para abrir um arquivo.
//Entrada: char* str (nome do arquivo).
//Saida: Ponteiro para o arquivo aberto.
//Pré-condição: O nome do arquivo deve ser válido.
//Pós-condição: O arquivo é aberto para leitura e escrita.
FILE* open_arq(char* str); 

//Descrição: Função para ler o cabeçalho do arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo).
//Saida: Ponteiro para o cabeçalho lido.
//Pré-condição: O arquivo deve estar aberto para leitura.
//Pós-condição: O cabeçalho é lido do início do arquivo.
cabecalho* ler_cab(FILE* arq);

//Descrição: Função para ler um livro de uma posição específica no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), int pos (posição do livro no arquivo).
//Saida: Ponteiro para o livro lido.
//Pré-condição: O arquivo deve estar aberto para leitura, a posição deve ser válida.
//Pós-condição: O livro é lido da posição especificada no arquivo.
livro* ler_livro(FILE* arq, int pos);

//Descrição: Função para criar um novo nó de livro.
//Entrada: int codigo, char* titulo, char* autor, char* editora, int edicao, int ano, float preco, int estoque.
//Saida: Ponteiro para o livro criado.
//Pré-condição: Os parâmetros devem ser válidos.
//Pós-condição: Um novo livro é criado e retornado.
livro* criar_no_livro(int codigo, char* titulo, char* autor, char* editora, int edicao, int ano, float preco, int estoque);

//Descrição: Função para cadastrar um livro no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), int codigo, char* titulo, char* autor, char* editora, int edicao, int ano, float preco, int estoque.
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura e escrita, os parâmetros devem ser válidos.
//Pós-condição: O livro é cadastrado no arquivo.
void cadastrar_livro(FILE* arq, int codigo, char* titulo, char* autor, char* editora, int edicao, int ano, float preco, int estoque);

//Descrição: Função para remover um livro do arquivo a partir do código do livro.
//Entrada: FILE* arq (ponteiro para o arquivo), int codigo (código do livro).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura e escrita, o código deve ser válido.
//Pós-condição: O livro é removido do arquivo.
void remover_livro(FILE* arq, int codigo);

//Descrição: Imprime os dados de um livro específico baseado no código fornecido.
//Entrada: FILE* arq (ponteiro para o arquivo), int codigo (código do livro).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura, o código deve ser válido.
//Pós-condição: Os dados do livro especificado são impressos no console.
void imprimir_dados_do_livro(FILE* arq, int codigo);

//Descrição: Lista todos os livros no arquivo com informações limitadas.
//Entrada: FILE* arq (ponteiro para o arquivo).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura.
//Pós-condição: Todos os livros no arquivo são listados no console com informações limitadas.
void listar_todos_os_livros(FILE* arq);

//Descrição: Imprime os títulos dos livros de um autor específico.
//Entrada: FILE* arq (ponteiro para o arquivo), char* autor (nome do autor).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura, o nome do autor deve ser válido.
//Pós-condição: Os títulos dos livros do autor especificado são impressos no console.
void imprimir_por_autor(FILE* arq, char* autor);

//Descrição: Imprime os dados de um livro específico baseado no título fornecido.
//Entrada: FILE* arq (ponteiro para o arquivo), char* titulo (título do livro).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura, o título deve ser válido.
//Pós-condição: Os dados do livro especificado são impressos no console.
void imprimir_por_titulo(FILE* arq, char* titulo);

//Descrição: Imprime o cálculo total de livros registrados.
//Entrada: FILE* arq (ponteiro para o arquivo).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura.
//Pós-condição: O total de livros registrados é impresso no console.
void imprimir_calculo_total(FILE* arq);

//Descrição: Adiciona uma posição livre no cabeçalho.
//Entrada: FILE* arq (ponteiro para o arquivo), int pos_livre (posição livre a ser adicionada).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura e escrita, a posição livre deve ser válida.
//Pós-condição: A posição livre é adicionada ao cabeçalho.
void adicionar_pos_livre(FILE* arq, int pos_livre);

//Descrição: Imprime as posições dos registros livres no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura.
//Pós-condição: As posições dos registros livres são impressas no console.
void imprimir_registros_livres(FILE* arq);

#endif