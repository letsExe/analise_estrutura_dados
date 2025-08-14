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
        cab->pos_raiz = -1;
        cab->pos_livre = -1;
        cab->pos_topo = 0;
        cab->qtd_de_livros = 0;
        escrever_cab(arq, cab);
        free(cab);
    }
    return arq;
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
        cab->pos_livre = aux->pos_esq;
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
    book->pos_esq = -1;
    book->pos_dir = -1;

    return book;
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

    if(cab->pos_raiz == -1) cab->pos_raiz = pos_atual;
    else{
        pos_ant = -1;
        pos_prox = cab->pos_raiz;

        while(pos_prox != -1){
            aux = ler_livro(arq, pos_prox);
            if(aux->codigo == book->codigo){
                printf("\nNao foi possivel cadastrar, o LIVRO com codigo %d ja existe\n\n", book->codigo);
                free(aux);
                free(book);
                free(cab);
                return;
            }else
            if(aux->codigo < book->codigo){
                pos_ant = pos_prox;
                pos_prox = aux->pos_dir;
                free(aux);
                aux = NULL;
            }else{
                pos_ant = pos_prox;
                pos_prox = aux->pos_esq;
                free(aux);
                aux = NULL;
            }
        }
        book->pos_esq = book->pos_dir = -1;
        if(pos_ant != -1){
            ant = ler_livro(arq, pos_ant);
            if(ant->codigo > book->codigo)  ant->pos_esq = pos_atual;
            else ant->pos_dir = pos_atual;
            escrever_livro(arq, ant, pos_ant);
            free(ant);
        }
        else cab->pos_raiz = pos_atual;
    }
    cab->qtd_de_livros += 1;
    escrever_livro(arq, book, pos_atual);
    free(book);
    escrever_cab(arq, cab);
    free(cab);
}

// Descrição: Função para adicionar uma posição livre no arquivo de livros.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_livre (posição do livro a ser marcada como livre).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura e escrita, e a posição livre deve ser válida.
// Pós-condição: A posição do livro removido é marcada como livre no arquivo.
void adicionar_pos_livre(FILE* arq, int pos_livre){
    cabecalho* cab = ler_cab(arq);
    livro* book = ler_livro(arq, pos_livre);
    book->pos_esq = cab->pos_livre;
    cab->pos_livre = pos_livre;
    escrever_livro(arq, book, pos_livre);
    free(book);

    escrever_cab(arq, cab);
    free(cab);
}

// Descrição: Função para encontrar a menor posição em uma subárvore binária de livros.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos (posição inicial da subárvore).
// Saída: Retorna a posição do livro com o menor código na subárvore.
// Pré-condição: O arquivo deve estar aberto para leitura e a posição inicial deve ser válida.
// Pós-condição: Nenhuma modificação é feita no arquivo.
int minimo(FILE* arq, int pos){
    livro* book = ler_livro(arq, pos);
    int posMin = pos;

    while(book->pos_esq != -1){
        posMin = book->pos_esq;
        free(book);
        book = ler_livro(arq, posMin);
    }

    free(book);
    return posMin;
}

// Descrição: Função para remover um livro da árvore binária de livros com base no código fornecido.
// Entrada: FILE* arq (ponteiro para o arquivo), int codigo (código do livro a ser removido), int pos_atual (posição atual na árvore).
// Saída: Retorna a nova posição da subárvore após a remoção.
// Pré-condição: O arquivo deve estar aberto para leitura e escrita, e o código deve existir.
// Pós-condição: O livro com o código fornecido é removido da árvore e sua posição é marcada como livre.
int remover_book(FILE* arq, int codigo, int pos_atual, cabecalho* cab) {
    if (pos_atual == -1) return -1;  // Caso base: nó inexistente

    livro* lv = ler_livro(arq, pos_atual);  // Lê o nó atual

    // Busca recursiva pela esquerda ou direita
    if (codigo < lv->codigo)
        lv->pos_esq = remover_book(arq, codigo, lv->pos_esq, cab);
    else if (codigo > lv->codigo)
        lv->pos_dir = remover_book(arq, codigo, lv->pos_dir, cab);
    else {
        // Caso o nó encontrado tenha apenas um filho ou nenhum
        if (lv->pos_esq == -1) {
            int temp = lv->pos_dir;
            // Adiciona a posição atual à lista de posições livres no cabeçalho
            lv->pos_esq = cab->pos_livre;  // Encadeia o registro livre
            cab->pos_livre = pos_atual;    // Atualiza o cabeçalho com a nova posição livre
            adicionar_pos_livre(arq, pos_atual);
            free(lv);
            return temp;  // Retorna a posição do filho direito
        } else if (lv->pos_dir == -1) {
            int temp = lv->pos_esq;
            // Adiciona a posição atual à lista de posições livres no cabeçalho
            lv->pos_esq = cab->pos_livre;  // Encadeia o registro livre
            cab->pos_livre = pos_atual;    // Atualiza o cabeçalho com a nova posição livre
            adicionar_pos_livre(arq, pos_atual);
            free(lv);
            return temp;  // Retorna a posição do filho esquerdo
        }

        // Caso o nó tenha dois filhos: substitui pelo mínimo da subárvore direita
        int temp = minimo(arq, lv->pos_dir);
        livro* min = ler_livro(arq, temp);
        
        // Copia as informações do mínimo para o nó atual
        lv->codigo = min->codigo;
        lv->ano = min->ano;
        strcpy(lv->autor, min->autor);
        lv->edicao = min->edicao;
        strcpy(lv->editora, min->editora);
        lv->estoque = min->estoque;
        lv->preco = min->preco;
        strcpy(lv->titulo, min->titulo);

        // Remove o nó mínimo da subárvore direita
        lv->pos_dir = remover_book(arq, min->codigo, lv->pos_dir, cab);
        free(min);  // Libera o nó mínimo
    }

    // Escreve o nó atualizado de volta no arquivo
    escrever_livro(arq, lv, pos_atual);
    free(lv);
    return pos_atual;
}


// Descrição: Função para remover um livro da árvore binária de livros, solicitando o código ao usuário.
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura e escrita.
// Pós-condição: O livro com o código fornecido é removido da árvore binária e a quantidade de livros é atualizada.
void remover_livro(FILE* arq) {
    cabecalho* cab = ler_cab(arq);  // Lê o cabeçalho do arquivo

    if (cab->pos_raiz == -1) {
        printf("OPS! O arquivo esta vazio\n");
        free(cab);
        return;
    }

    // Lê o código do livro a ser removido
    int codigo;
    printf("Digite o codigo do livro a ser removido: ");
    scanf("%d%*c", &codigo);

    // Verifica se o livro existe
    int flag = buscar_por_codigo(arq, cab->pos_raiz, codigo);
    if (flag != 1) {
        printf("LIVRO NAO EXISTE\n");
        free(cab);
        return;
    }

    // Remove o livro e ajusta a raiz, se necessário
    int nova_raiz = remover_book(arq, codigo, cab->pos_raiz, cab);
    cab->pos_raiz = nova_raiz;

    // Decrementa a quantidade de livros e escreve o cabeçalho atualizado
    cab->qtd_de_livros -= 1;
    escrever_cab(arq, cab);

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

// Descrição: Função para imprimir os dados de um livro específico, baseado em seu código.
// Entrada: FILE* arq (ponteiro para o arquivo), int codigo (código do livro a ser impresso).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e o código deve ser válido.
// Pós-condição: Imprime os detalhes do livro se encontrado, ou uma mensagem indicando que o livro não foi encontrado.
void imprimir_dados_do_livro(FILE* arq, int codigo) {
    cabecalho* cab = ler_cab(arq);
    int pos_atual = cab->pos_raiz;  // Começa pela raiz da árvore
    livro* aux = NULL;

    while (pos_atual != -1) {
        aux = ler_livro(arq, pos_atual);

        if (codigo == aux->codigo) {
            printf("CODIGO DO LIVRO: %d\nTITULO: %s\nAUTOR: %s\nEDITORA: %s\nEDICAO: %d\nANO: %d\nPRECO: %.2f\nESTOQUE: %d\n\n",
                   aux->codigo, aux->titulo, aux->autor, aux->editora, aux->edicao, aux->ano, aux->preco, aux->estoque);
            break;  // Livro encontrado, sai do loop
        }

        if (codigo < aux->codigo) pos_atual = aux->pos_esq;  // Vai para o filho esquerdo
        else
            pos_atual = aux->pos_dir;  // Vai para o filho direito

        free(aux);
        aux = NULL;
    }

    if (pos_atual == -1) 
        printf("Livro com codigo %d nao encontrado.\n", codigo);

    free(cab);
}

// Descrição: Função recursiva para imprimir os livros em ordem crescente de código (percurso in-ordem).
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Imprime os códigos e títulos dos livros em ordem crescente.
void imprimir_in_ordem(FILE* arq, int pos_atual){
    if(pos_atual == -1) return;
    livro* aux = ler_livro(arq, pos_atual);

    imprimir_in_ordem(arq, aux->pos_esq);
    printf("CODIGO DO LIVRO: %d | TITULO: %s\n", aux->codigo, aux->titulo);
    imprimir_in_ordem(arq, aux->pos_dir);

    free(aux);
}

// Descrição: Função para listar todos os livros em ordem crescente de código.
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime os códigos e títulos de todos os livros em ordem crescente.
void listar_todos_os_livros(FILE* arq){
    cabecalho* cab = ler_cab(arq);
    imprimir_in_ordem(arq, cab->pos_raiz);
    free(cab);
}

// Descrição: Função para imprimir os livros por nível (traversal em largura).
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime os códigos dos livros em cada nível da árvore binária.
void imprime_por_nivel(FILE* arq){
    cabecalho* cab = ler_cab(arq);

    if(cab->pos_raiz == -1) {
        printf("Arquivo Vazio\n");
        free(cab);
        return;
    }

    livro* book = ler_livro(arq, cab->pos_raiz);

    if(book == NULL) return;

    // fila para cada nível
    livro** fila = (livro**)malloc(sizeof(livro*)*1000);
    int prim = 0, ult = 0;
    fila[ult] = book;

    while (prim <= ult) {
        int count = ult - prim + 1;
        for (int i = 0; i < count; i++) {
            livro* temp = fila[prim];
            printf("%d ", temp->codigo); 
            prim++;

            if (temp->pos_esq != -1) {
                fila[++ult] = ler_livro(arq, temp->pos_esq);
            }
            if (temp->pos_dir != -1) {
                fila[++ult] = ler_livro(arq, temp->pos_dir);
            }
        }
        printf("\n");
    }
}

// Descrição: Função recursiva que imprime a árvore binária formatada, no estilo de uma lista aninhada.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Imprime a árvore formatada no estilo "[codigo, [subárvore esquerda], [subárvore direita]]".
void imprimir_arvore_formatada(FILE* arq, int pos_atual) {
    if (pos_atual == -1) {
        printf("[]");
        return;
    }

    livro* aux = ler_livro(arq, pos_atual);
    printf("[%d, ", aux->codigo);

    imprimir_arvore_formatada(arq, aux->pos_esq);
    printf(", ");
    imprimir_arvore_formatada(arq, aux->pos_dir);
    printf("]");

    free(aux);
}

// Descrição: Função que inicia a impressão formatada da árvore binária de livros.
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime a árvore de livros como uma lista aninhada.
void imprimir_arvore_como_lista(FILE* arq) {
    cabecalho* cab = ler_cab(arq);

    if (cab->pos_raiz == -1) {
        printf("[]\n"); 
        free(cab);
        return;
    }

    imprimir_arvore_formatada(arq, cab->pos_raiz);
    printf("\n");

    free(cab); 
}

// Descrição: Função recursiva que busca livros de um autor específico e os imprime.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore), const char* autor (nome do autor a ser buscado).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Imprime os títulos dos livros encontrados do autor especificado.
void busca_por_autor(FILE* arq, int pos_atual, const char* autor) {
    if (pos_atual == -1) return;
    
    livro* aux = ler_livro(arq, pos_atual);
    busca_por_autor(arq, aux->pos_esq, autor);

    if (strcmp(aux->autor, autor) == 0) printf("TITULO: %s\n", aux->titulo);
    
    busca_por_autor(arq, aux->pos_dir, autor);

    free(aux); 
}

// Descrição: Função recursiva que busca livros por codigo.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore), int codigo (codigo do livro a ser buscado).
// Saída: 0 para caso nao encontrar o livro ou 1 para caso encontrar o livro.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Nenhuma
int buscar_por_codigo(FILE* arq, int pos_atual, int cod){
//faz a busca no metodo árvore binaria de busca
    if(pos_atual == -1) return -1;
    else{
        livro* aux = ler_livro(arq, pos_atual);
    
        if(aux->codigo > cod) return buscar_por_codigo(arq, aux->pos_esq, cod);//todos os codigos menores que a raiz se encontram a esquerda
        else if(aux->codigo < cod) return buscar_por_codigo(arq, aux->pos_dir, cod);//todos os codigos maiores que a raiz se encontram a direita

        free(aux);
        return 1;
    }

}

// Descrição: Função que inicia a busca e impressão dos livros de um autor específico.
// Entrada: FILE* arq (ponteiro para o arquivo), char* autor (nome do autor a ser buscado).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime todos os livros do autor especificado, ou uma mensagem informando que a árvore está vazia.
void imprimir_por_autor(FILE* arq, char* autor) {
    cabecalho* cab = ler_cab(arq);

    if (cab->pos_raiz == -1) {
        printf("A arvore esta vazia.\n");
        free(cab);
        return;
    }

    printf("Livros do autor %s:\n", autor);
    busca_por_autor(arq, cab->pos_raiz, autor);
    printf("\n");

    free(cab);  
}

// Descrição: Função recursiva que busca e imprime as informações de um livro com o título especificado.
// Entrada: FILE* arq (ponteiro para o arquivo), int pos_atual (posição atual na árvore), const char* titulo (título do livro a ser buscado).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura, e a posição deve ser válida.
// Pós-condição: Imprime os detalhes do livro encontrado com o título especificado.
void busca_por_titulo(FILE* arq, int pos_atual, const char* titulo) {
    if (pos_atual == -1) return; 

    livro* aux = ler_livro(arq, pos_atual);
    busca_por_titulo(arq, aux->pos_esq, titulo);

    if (strcmp(aux->titulo, titulo) == 0) {
        printf("CODIGO DO LIVRO: %d\n", aux->codigo);
        printf("TITULO: %s\n", aux->titulo);
        printf("AUTOR: %s\n", aux->autor);
        printf("EDITORA: %s\n", aux->editora);
        printf("EDICAO: %d\n", aux->edicao);
        printf("ANO: %d\n", aux->ano);
        printf("PRECO: %.2f\n", aux->preco);
        printf("ESTOQUE: %d\n\n", aux->estoque);
    }
    busca_por_titulo(arq, aux->pos_dir, titulo);

    free(aux);
}

// Descrição: Função que inicia a busca e impressão de um livro com o título especificado.
// Entrada: FILE* arq (ponteiro para o arquivo), char* titulo (título do livro a ser buscado).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime os detalhes do livro com o título especificado, ou uma mensagem informando que a árvore está vazia.
void imprimir_por_titulo(FILE* arq, char* titulo) {
    cabecalho* cab = ler_cab(arq);

    if (cab->pos_raiz == -1) {
        printf("A arvore esta vazia.\n");
        free(cab);
        return;
    }

    printf("Buscando livro com titulo: %s\n", titulo);
    busca_por_titulo(arq, cab->pos_raiz, titulo);
    printf("\n");

    free(cab); 
}

// Descrição: Função que imprime todas as posições de registros livres no arquivo.
// Entrada: FILE* arq (ponteiro para o arquivo).
// Saída: Nenhuma.
// Pré-condição: O arquivo deve estar aberto para leitura.
// Pós-condição: Imprime as posições dos registros livres no arquivo, ou uma mensagem informando que o arquivo está vazio.
void imprimir_registros_livres(FILE* arq) {
    cabecalho* cab = ler_cab(arq);

    if(cab->pos_raiz == -1) {
        printf("Arquivo Vazio\n");
        free(cab);
        return;
    }

    int pos_livre = cab->pos_livre;

    printf("Posicoes de registros livres:\n");

    while (pos_livre != -1) {
        printf("%d ", pos_livre);
        livro* book = ler_livro(arq, pos_livre);
        pos_livre = book->pos_esq;  // Pos_livre deve estar encadeado na lista de livres
        free(book);
    }

    free(cab);
}