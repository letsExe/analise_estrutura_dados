#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_ALFABETO 26
#define ASCII_BASE 97 // Código da letra 'a' em ASCII

typedef struct no {
    struct no *filho[TAM_ALFABETO];
    char *s;   // Subpalavra do nó
    int pos;   // Posição da string a ser testada
    int n;     // Quantidade de filhos não-nulos
} noPAT;

typedef noPAT *PAT;

// Cria um novo nó da arvore PATRICIA
PAT cria_no(char *s, int pos) {
    PAT novo = (PAT)malloc(sizeof(noPAT));
    if (!novo) {
        printf("Erro ao alocar memória.\n");
        exit(1);
    }
    for (int i = 0; i < TAM_ALFABETO; i++)
        novo->filho[i] = NULL;
    novo->s = strdup(s);
    novo->pos = pos;
    novo->n = 0;
    return novo;
}

// Função auxiliar para encontrar a posição do primeiro caractere diferente entre duas strings
int pos_diferente(char *str1, char *str2) {
    int i = 0;
    while (i < strlen(str1) && i < strlen(str2) && str1[i] == str2[i]) {
        i++;
    }
    return i;
}

// Insere uma string na arvore PATRICIA
PAT insere(PAT raiz, char *s) {
    if (!raiz) {
        return cria_no(s, 0);
    }

    PAT atual = raiz, anterior = NULL;
    int indice, pos;

    while (atual) {
        pos = pos_diferente(atual->s, s);
        
        if (pos == strlen(atual->s)) { // Percorre até onde são iguais
            indice = s[pos] - ASCII_BASE;
            anterior = atual;
            atual = atual->filho[indice];
        } else {
            // Precisamos dividir o nó atual
            PAT novo_interno = cria_no(atual->s, pos);
            strcpy(novo_interno->s, atual->s);
            novo_interno->s[pos] = '\0'; // Divide a string
            
            // Atualiza a referência do nó dividido
            indice = atual->s[pos] - ASCII_BASE;
            novo_interno->filho[indice] = atual;
            novo_interno->n = 1;

            // Atualiza a string original para representar a parte restante
            memmove(atual->s, &atual->s[pos], strlen(atual->s) - pos + 1);
            atual->pos = pos;

            // Agora, insere a nova palavra no local correto
            indice = s[pos] - ASCII_BASE;
            novo_interno->filho[indice] = cria_no(s, pos);
            novo_interno->n++;

            if (anterior) {
                indice = novo_interno->s[0] - ASCII_BASE;
                anterior->filho[indice] = novo_interno;
            } else {
                return novo_interno; // Nova raiz
            }
            return raiz;
        }
    }

    // Se chegou ao final de um ramo, insere a nova palavra
    indice = s[pos] - ASCII_BASE;
    anterior->filho[indice] = cria_no(s, pos);
    anterior->n++;

    return raiz;
}

// Função auxiliar para imprimir a arvore PATRICIA
void imprime(PAT raiz, int nivel) {
    if (!raiz) return;
    
    for (int i = 0; i < nivel; i++) printf("  ");
    printf("|-- %s (pos: %d, filhos: %d)\n", raiz->s, raiz->pos, raiz->n);

    for (int i = 0; i < TAM_ALFABETO; i++) {
        if (raiz->filho[i])
            imprime(raiz->filho[i], nivel + 1);
    }
}

// Função para liberar memória da arvore
void libera(PAT raiz) {
    if (!raiz) return;
    for (int i = 0; i < TAM_ALFABETO; i++) {
        if (raiz->filho[i])
            libera(raiz->filho[i]);
    }
    free(raiz->s);
    free(raiz);
}


int busca(PAT r, char *str) {
    if (r == NULL) return 0;

    int i = pos_diferente(r->s, str);

    // Se a string do nó é igual ao começo da string procurada
    if (i == strlen(r->s)) {
        // Se acabaram os caracteres na string buscada, verifica se o nó termina exatamente aqui
        if (i == strlen(str)) return 1;

        // Continua a busca no filho correspondente ao próximo caractere da string
        int indice = str[i] - ASCII_BASE;
        if (indice >= 0 && indice < TAM_ALFABETO && r->filho[indice]) {
            // Aqui está o ajuste: chama a busca passando o restante da string
            return busca(r->filho[indice], str + i);
        } else {
            return 0;
        }
    }

    // Se não bate ou diverge antes de acabar o nó
    return 0;
}


// Teste da implementação
int main() {
    PAT raiz = NULL;
    
    raiz = insere(raiz, "romanoo");
    raiz = insere(raiz, "romantico");
    raiz = insere(raiz, "romulo");
    raiz = insere(raiz, "russo");
    raiz = insere(raiz, "rua");

    printf("arvore PATRICIA:\n");
    imprime(raiz, 0);

    char *palavra = "rua";
    if (busca(raiz, palavra)) {
        printf("'%s' esta na arvore.\n", palavra);
    } else {
        printf("'%s' nao esta na arvore.\n", palavra);
    }


    libera(raiz);
    return 0;
}
