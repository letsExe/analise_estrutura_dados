#include "lotes.h"
#include "livraria.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Descrição: Função para remover espaços em branco no início e no fim de uma string
// Entrada: Ponteiro para uma string (char *str)
// Saída: Ponteiro para a string modificada (char *)
// Pré-condição: A string de entrada deve ser válida e não nula
// Pós-condição: A string retornada terá os espaços em branco iniciais e finais removidos
char* ignore_space(char *str) {
    char *start = str;
    char *end;

    while (isspace(*start)) start++;
    if (*start == 0) {  
        *str = '\0';   
        return str;
    }

    end = start + strlen(start) - 1;
    while (end > start && isspace(*end)) end--;


    end[1] = '\0';

    if (start != str) {
        memmove(str, start, end - start + 2); 
    }

    return str;
}

// Descrição: Função para converter uma string que representa um preço em float, substituindo ',' por '.'
// Entrada: Ponteiro para uma string (char preco_str[])
// Saída: Valor float convertido da string
// Pré-condição: A string de entrada deve ser válida e representar um número decimal
// Pós-condição: A string será modificada para substituir ',' por '.' e o valor float será retornado
float string_to_float (char preco_str[]) {
    for (int i = 0; i < strlen(preco_str); i++){
        if (preco_str[i] == ',')
            preco_str[i] = '.';
    }

    return atof(preco_str);
}

// Descrição: Função para ler um arquivo de livros e cadastrar cada livro na lista
// Entrada: Nome do arquivo (char* nome_arq), Ponteiro para a lista de livros (FILE* livros)
// Saída: Ponteiro atualizado para a lista de livros (FILE*)
// Pré-condição: O arquivo deve existir e estar no formato correto
// Pós-condição: Todos os livros do arquivo serão lidos e cadastrados na lista
FILE* ler_arquivo(char* nome_arq, FILE* livros){
    FILE* arquivo = fopen(nome_arq, "r");

    if(arquivo == NULL){
        perror("Erro ao abrir o arquivo\n");
        exit(1);
    }
    else    
        printf("Arquivo carregado com sucesso\n\n");
    
    aux_livro* aux = malloc(sizeof(aux_livro));
   

    while (fscanf(arquivo, "%[^;]%*c%[^;]%*c%[^;]%*c%[^;]%*c%[^;]%*c%[^;]%*c%[^;]%*c%[^\n]%*c", aux->cod, aux->titulo, aux->autor, aux->edtr, aux->edc, aux->ano, aux->preco, aux->estoque) != EOF) {

        ignore_space(aux->cod); int cod = atoi(aux->cod);
        ignore_space(aux->titulo);
        ignore_space(aux->autor);
        ignore_space(aux->edtr);
        ignore_space(aux->edc); int edc = atoi(aux->edc);
        ignore_space(aux->ano); int ano = atoi(aux->ano);
        ignore_space(aux->preco); float preco = string_to_float(aux->preco);
        ignore_space(aux->estoque); int estoque = atoi(aux->estoque);

        livro* l = criar_no_livro(cod, aux->titulo, aux->autor, aux->edtr, edc, ano, preco, estoque);
        cadastrar_livro(livros, cod, aux->titulo, aux->autor, aux->edtr, edc, ano, preco, estoque);
    }

    fclose(arquivo);
    //printf("chegou aqui yupiii\n\n"); 
    return livros;   
}