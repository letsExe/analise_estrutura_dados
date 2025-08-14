#include <stdio.h>
#include <stdlib.h>
#include "livraria.h"
#include "lotes.h"
#include "menu.h"

int main(){
    FILE* arq = open_arq("livraria.bin");

    int op;
    cabecalho* cab = (cabecalho*)malloc(sizeof(cabecalho));

    fseek(arq, 0, SEEK_SET);
    fread(cab, sizeof(cabecalho), 1, arq);
    livro* novo_livro = NULL;
    int codigo, edicao, ano, estoque;
    float preco;
    char titulo[151], autor[201], editora[51], str[100], preco_str[20];


    do{

        interface();
        imprimir_opcoes();
        scanf("%d%*c", &op);
        printf("\n");

        switch(op){
            case 1:
                printf("Digite o codigo do livro: ");
                scanf("%d%*c", &codigo);
                printf("Digite o titulo do livro: ");
                scanf("%[^\n]%*c", &titulo);
                printf("Digite o autor do livro: ");
                scanf("%[^\n]%*c", &autor);
                printf("Digite a editora do livro: ");
                scanf("%[^\n]%*c", &editora);
                printf("Digite a edicao do livro: ");
                scanf("%d%*c", &edicao);
                printf("Digite o ano do livro: ");
                scanf("%d%*c", &ano);
                printf("Digite o preço do livro: ");
                fgets(preco_str, 20, stdin);
                printf("Digite quanto tem no estoque: ");
                scanf("%d%*c", &estoque);
                
                for (int i = 0; i < strlen(preco_str); i++) {
                    if (preco_str[i] == ',') {
                        preco_str[i] = '.';
                    }
                }   

                preco = atof(preco_str);    
                cadastrar_livro(arq, codigo, titulo, autor, editora, edicao, ano, preco, estoque);
                break;

            case 2:
                remover_livro(arq);
                break;

            case 3:
                printf("Ha os livros: \n");
                listar_todos_os_livros(arq);
                break;

            case 4: 
                printf("Digite o autor do livro a ser buscado: ");
                scanf("%[^\n]%*c", &autor);
                imprimir_por_autor(arq, autor);
                break;

            case 5:
                printf("Digite o titulo do livro a ser buscado: ");
                scanf("%[^\n]%*c", &titulo);
                imprimir_por_titulo(arq, titulo);
                break;

            case 6:
                imprimir_calculo_total(arq);
                break;

            case 7:
                printf("Digite o codigo do livro a ser buscado: ");
                scanf("%d%*c", &codigo); 
                imprimir_dados_do_livro(arq, codigo);
                break;

            case 8: 
                imprimir_registros_livres(arq);
                break;

            case 9:
                imprime_por_nivel(arq);
                break;

            case 10:
                imprimir_arvore_como_lista(arq);
                break;
                
            case 11:
                printf("Digite o nome do arquivo txt: ");
                scanf("%[^\n]%*c", str);
                arq = ler_arquivo(str, arq);
                break;

            case 0: 
                printf("Saindo do programa...\n\n");
                break;

            default:
                printf("Opcao invalida.\n");
                break;
        }
    } while(op != 0);
    
    fclose(arq);

    return 0;
}