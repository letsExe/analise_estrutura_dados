#include <stdio.h>
#include <stdlib.h>

#define ORDEM 5

typedef struct no {
    void **ponteiro;   // Ponteiros para filhos ou para registros (em folhas)
    int *chave;        // Vetor de chaves armazenadas no nó
    struct no* pai;    // Ponteiro para o nó pai
    int eh_folha;      // Indica se o nó é uma folha (1) ou um nó interno (0)
    int n;             // Número de chaves armazenadas no nó
} arvBMais;


arvBMais* inicializa_no(){
    arvBMais* r = (arvBMais*) malloc (sizeof(arvBMais));

    r->ponteiro =  malloc((ORDEM+1)*sizeof(void *));
    r->chave = malloc((ORDEM)*sizeof(int));
    r->pai = NULL;
    r->eh_folha = 1;
    r->n = 0;

    return r;
}

int vazia(arvBMais* r){
    return r == NULL;
}

int buscar_chave(arvBMais* no, int chave, int *posicao) {
    for ((*posicao) = 0; (*posicao) < no->n; (*posicao)++) {
        if (chave == no->chave[(*posicao)]) return 1;  // Chave encontrada
        else if (chave < no->chave[(*posicao)]) break; // Determina posição de inserção
    }
    return 0; // Chave não encontrada
}

void adicionar_direita(arvBMais* pai, int pos, int chave, arvBMais* filho) {
    for (int i = pai->n; i > pos; i--) {
        pai->chave[i] = pai->chave[i - 1];
        pai->ponteiro[i + 1] = pai->ponteiro[i];
    }
    pai->chave[pos] = chave;
    pai->ponteiro[pos + 1] = filho;
    pai->n++;
}

arvBMais* inserir(arvBMais* raiz, int chave) {
    if (vazia(raiz)) {  
        raiz = inicializar_no();
        raiz->chave[0] = chave;
        raiz->n = 1;
    } else {
        inserir_aux(raiz, chave);
        if (raiz->n == ORDEM) raiz = dividir_raiz(raiz);
    }
    return raiz;
}

void inserir_aux(arvBMais* no, int chave) {
    int pos;

    if (!buscar_chave(no, chave, &pos)) { // Se a chave ainda não existe
        if (no->eh_folha) adicionar_direita(no, pos, chave, NULL);
        else {
            inserir_aux((arvBMais*)no->ponteiro[pos], chave);
            if (((arvBMais*)no->ponteiro[pos])->n == ORDEM) {
                no = dividir_no(no, (arvBMais*)no->ponteiro[pos]);
            }
        }
    }
}

arvBMais* troca_chave(arvBMais* dest, arvBMais* src, int pos_i, int pos_j, int limite) {
    int i, j;
    for (i = pos_i, j = pos_j; i < limite; i++, j++) {
        dest->chave[i] = src->chave[j];
        dest->ponteiro[i] = src->ponteiro[j];
    }
    dest->ponteiro[i] = src->ponteiro[j];
    dest->n = i;
    return dest;
}

arvBMais* dividir_raiz(arvBMais* no) {
    arvBMais* filho_esq = inicializar_no();
    arvBMais* filho_dir = inicializar_no();
    int meio = ORDEM / 2;

    filho_esq = troca_chave(filho_esq, no, 0, 0, meio);
    if (no->eh_folha) filho_dir = troca_chave(filho_dir, no, 0, meio, no->n - meio);
    else filho_dir = troca_chave(filho_dir, no, 0, meio + 1, no->n - (meio + 1));

    if (no->eh_folha) {
        filho_esq->ponteiro[filho_esq->n] = filho_dir;
        filho_dir->ponteiro[filho_dir->n] = NULL;
    } else filho_esq->eh_folha = filho_dir->eh_folha = 0;

    filho_esq->pai = filho_dir->pai = no;

    no->chave[0] = no->chave[meio];
    no->n = 1;
    no->ponteiro[0] = filho_esq;
    no->ponteiro[1] = filho_dir;
    no->eh_folha = 0;

    return no;
}

arvBMais* dividir_no(arvBMais* pai, arvBMais* filho) {
    arvBMais* filho_dir = inicializar_no();
    int i, j, meio = ORDEM / 2;

    if (filho->eh_folha) {
        filho_dir->chave[0] = filho->chave[meio];
        for (i = 1, j = meio + 1; j < filho->n; i++, j++) {
            filho_dir->chave[i] = filho->chave[j];
            filho_dir->ponteiro[i] = filho->ponteiro[j];
        }
    } else {
        for (i = 0, j = meio + 1; j < filho->n; i++, j++) {
            filho_dir->chave[i] = filho->chave[j];
            filho_dir->ponteiro[i] = filho->ponteiro[j];
        }
    }
    filho_dir->ponteiro[i] = filho->ponteiro[j];
    filho_dir->n = i;
    filho_dir->pai = pai;

    for (i = meio + 1; i <= filho->n; i++) filho->ponteiro[i] = NULL;
    filho->n = meio;

    int nova_pos = 0;
    while (nova_pos < pai->n && filho->chave[meio] > pai->chave[nova_pos]) nova_pos++;

    for (i = pai->n; i > nova_pos; i--) {
        pai->chave[i] = filho->chave[i - 1];
        pai->ponteiro[i + 1] = pai->ponteiro[i];
    }

    pai->chave[nova_pos] = filho->chave[meio];
    pai->ponteiro[nova_pos + 1] = filho_dir;
    pai->n++;

    return pai;
}

void imprime_intervalo(arvBMais *r, int a, int b){
    if(vazia(r)) return;

    
}
