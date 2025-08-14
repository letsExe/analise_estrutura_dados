#ifndef LOTES_H
#define LOTES_H

#include <stdio.h>

// Descrição: Função para remover espaços em branco no início e no fim de uma string
// Entrada: Ponteiro para uma string (char *str)
// Saída: Ponteiro para a string modificada (char *)
// Pré-condição: A string de entrada deve ser válida e não nula
// Pós-condição: A string retornada terá os espaços em branco iniciais e finais removidos
char* ignore_space(char *str);

// Descrição: Função para converter uma string que representa um preço em float, substituindo ',' por '.'
// Entrada: Ponteiro para uma string (char preco_str[])
// Saída: Valor float convertido da string
// Pré-condição: A string de entrada deve ser válida e representar um número decimal
// Pós-condição: A string será modificada para substituir ',' por '.' e o valor float será retornado
float string_to_float (char preco_str[]);

// Descrição: Função para ler um arquivo de livros e cadastrar cada livro na lista
// Entrada: Nome do arquivo (char* nome_arq), Ponteiro para a lista de livros (FILE* livros)
// Saída: Ponteiro atualizado para a lista de livros (FILE*)
// Pré-condição: O arquivo deve existir e estar no formato correto
// Pós-condição: Todos os livros do arquivo serão lidos e cadastrados na lista
FILE* ler_arquivo(char* nome_arq, FILE* livros);


#endif