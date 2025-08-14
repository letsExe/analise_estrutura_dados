#include "menu.h"

//Descrição: Exibe a interface inicial do programa.
//Entrada: Nenhuma.
//Retorno: Nenhum.
//Pré-condição: Nenhuma.
//Pós-condição: A interface inicial é exibida no console.
void interface(){
        printf("\n");
        printf("---------------------------------\n");
        printf("  /$$$$$$ /$$$$$$$$ /$$$$$$$\n");
        printf(" /$$__ $$| $$_____/| $$__ $$\n");
        printf("| $$\\$$| $$$ | $$\\$\n");
        printf("| $$$$$$$$| $$$$$ | $$ | $$\n");
        printf("| $$__$$| $$__/ | $$ | $$\n");
        printf("| $$ | $$| $$ | $$ | $$\n");
        printf("| $$ | $$| $$$$$$$$| $$$$$$$/\n");
        printf("|__/ |__/|________/|_______/\n");
        printf("---------------------------------\n");
        printf("\n");
}

//Descrição: Imprime as opções de operação do programa para o usuário.
//Entrada: Nenhuma.
//Retorno: Nenhum.
//Pré-condição: Nenhuma.
//Pós-condição: As opções de operação são exibidas no console.
void imprimir_opcoes(){
        printf("Escolha uma opcao:\n");
        printf("\n");
        printf("0 - Sair do programa\n");
        printf("1 - Cadastrar livro\n");
        printf("2 - Remover livro\n");
        printf("3 - Listar todos os livros\n");
        printf("4 - Buscar por autor\n");
        printf("5 - Buscar por titulo\n");
        printf("6 - Total de livros\n");
        printf("7 - Imprimir dados do livro\n");
        printf("8 - Imprimir lista de registros livres\n");
        printf("9 - Imprimir arvore por niveis\n");
        printf("10 - Imprimir arvore formatada como lista\n");
        printf("11 - Carregar arquivo de lote\n");
        printf("\nInsira a opcao: ");
}