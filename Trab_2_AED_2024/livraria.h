#ifndef ARVORE_H
#define ARVORE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 256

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


typedef struct livro{
    int codigo;
    char titulo[151];
    char autor[201];
    char editora[51];
    int edicao;
    int ano;
    float preco;
    int estoque;
    int pos_esq;
    int pos_dir;
} livro;

typedef struct cabecalho{
    int pos_raiz; 
    int pos_topo;   
    int pos_livre;  
    int qtd_de_livros;
} cabecalho;

//Descrição: Função para escrever o cabeçalho no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), cabecalho* cab (ponteiro para o cabeçalho).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para escrita, o cabeçalho deve ser válido.
//Pós-condição: O cabeçalho é escrito no início do arquivo.
void escrever_cab(FILE* arq, cabecalho* cab);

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

//Descrição: Função para escrever um livro em uma posição específica no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), livro* cont (ponteiro para o livro), int pos (posição no arquivo).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para escrita, a posição deve ser válida, o livro deve ser válido.
//Pós-condição: O livro é escrito na posição especificada no arquivo.
void escrever_livro(FILE* arq, livro* cont, int pos);

//Descrição: Função para abrir um arquivo.
//Entrada: char* str (nome do arquivo).
//Saida: Ponteiro para o arquivo aberto.
//Pré-condição: O nome do arquivo deve ser válido.
//Pós-condição: O arquivo é aberto para leitura e escrita.
FILE* open_arq(char* str);

//Descrição: Função para buscar a posição disponível para inserir um livro no arquivo.
//Entrada: FILE* arq (ponteiro para o arquivo), cabecalho* cab (ponteiro para o cabeçalho).
//Saida: Posição disponível para inserir o livro.
//Pré-condição: O arquivo deve estar aberto para leitura e escrita, o cabeçalho deve ser válido.
//Pós-condição: A posição disponível é retornada.
int buscar_pos_disp(FILE* arq, cabecalho* cab);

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

// Descrição: Função para adicionar uma posição livre no arquivo de livros.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_livre (posição do livro a ser marcada como livre).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura e escrita, e a posição livre deve ser válida.
// Pós-condição: A posição do livro removido é marcada como livre no arquivo.
void adicionar_pos_livre(FILE* arq, int pos_livre);

// Descrição: Função para encontrar a menor posição em uma subárvore binária de livros.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos (posição inicial da subárvore).
// Saída: Retorna a posição do livro com o menor código na subárvore.
// Pré-condição: O arquivo deve estar aberto para leitura e a posição inicial deve ser válida.
// Pós-condição: Nenhuma modificação é feita no arquivo.
int minimo(FILE* arq, int pos);

// Descrição: Função para remover um livro da árvore binária de livros com base no código fornecido.
// Entrada: FILE* arq (ponteiro para o arquivo), int codigo (código do livro a ser removido), int pos_atual (posição atual na árvore).
// Saída: Retorna a nova posição da subárvore após a remoção.
// Pré-condição: O arquivo deve estar aberto para leitura e escrita, e o código deve existir.
// Pós-condição: O livro com o código fornecido é removido da árvore e sua posição é marcada como livre.
int remover_book(FILE* arq, int codigo, int pos_atual, cabecalho* cab);

// Descrição: Função para remover um livro da árvore binária de livros, solicitando o código ao usuário.
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura e escrita.
// Pós-condição: O livro com o código fornecido é removido da árvore binária e a quantidade de livros é atualizada.
void remover_livro(FILE* arq);

//Descrição: Imprime o cálculo total de livros registrados.
//Entrada: FILE* arq (ponteiro para o arquivo).
//Saida: Nenhuma.
//Pré-condição: O arquivo deve estar aberto para leitura.
//Pós-condição: O total de livros registrados é impresso no console.
void imprimir_calculo_total(FILE* arq);

// Descrição: Função para imprimir os dados de um livro específico, baseado em seu código.
// Entrada: FILE* arq (ponteiro para o arquivo), int codigo (código do livro a ser impresso).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e o código deve ser válido.
// Pós-condição: Imprime os detalhes do livro se encontrado, ou uma mensagem indicando que o livro não foi encontrado.
void imprimir_dados_do_livro(FILE* arq, int codigo);

// Descrição: Função recursiva para imprimir os livros em ordem crescente de código (percurso in-ordem).
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Imprime os códigos e títulos dos livros em ordem crescente.
void imprimir_in_ordem(FILE* arq, int pos_atual);

// Descrição: Função para listar todos os livros em ordem crescente de código.
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime os códigos e títulos de todos os livros em ordem crescente.
void listar_todos_os_livros(FILE* arq);

// Descrição: Função para imprimir os livros por nível (traversal em largura).
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime os códigos dos livros em cada nível da árvore binária.
void imprime_por_nivel(FILE* arq);

// Descrição: Função recursiva que imprime a árvore binária formatada, no estilo de uma lista aninhada.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Imprime a árvore formatada no estilo "[codigo, [subárvore esquerda], [subárvore direita]]".
void imprimir_arvore_formatada(FILE* arq, int pos_atual);

// Descrição: Função que inicia a impressão formatada da árvore binária de livros.
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime a árvore de livros como uma lista aninhada.
void imprimir_arvore_como_lista(FILE* arq);
// Descrição: Função recursiva que busca livros de um autor específico e os imprime.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore), const char* autor (nome do autor a ser buscado).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Imprime os títulos dos livros encontrados do autor especificado.
void busca_por_autor(FILE* arq, int pos_atual, const char* autor);

// Descrição: Função que inicia a busca e impressão dos livros de um autor específico.
// Entrada: FILE* arq (ponteiro para o arquivo), char* autor (nome do autor a ser buscado).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime todos os livros do autor especificado, ou uma mensagem informando que a árvore está vazia.
void imprimir_por_autor(FILE* arq, char* autor);

// Descrição: Função recursiva que busca livros por codigo.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore), int codigo (codigo do livro a ser buscado).
// Saída: 0 para caso nao encontrar o livro ou 1 para caso encontrar o livro.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Nenhuma
int buscar_por_codigo(FILE* arq, int pos_atual, int cod);

// Descrição: Função recursiva que busca e imprime as informações de um livro com o título especificado.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore), const char* titulo (título do livro a ser buscado).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Imprime os detalhes do livro encontrado com o título especificado.
void busca_por_titulo(FILE* arq, int pos_atual, const char* titulo);

// Descrição: Função que inicia a busca e impressão de um livro com o título especificado.
// Entrada: FILE* arq (ponteiro para o arquivo), char* titulo (título do livro a ser buscado).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime os detalhes do livro com o título especificado, ou uma mensagem informando que a árvore está vazia.
void imprimir_por_titulo(FILE* arq, char* titulo);

// Descrição: Função que imprime todas as posições de registros livres no arquivo.
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime as posições dos registros livres no arquivo, ou uma mensagem informando que o arquivo está vazio.
void imprimir_registros_livres(FILE* arq);

#endif