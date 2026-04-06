#include <stdio.h>
#include <stdlib.h>

struct no {
    int info;
    struct no *dir;
    struct no *esq;
    int altura; 
};

typedef struct no* avl;

int maior(int a, int b) {
    return (a > b) ? a : b;
}

int altura_no(avl r) {
    if (r == NULL)
        return -1;
    return r->altura;
}

int fator_balanceamento(avl r) {
    if (r == NULL)
        return 0;
    return altura_no(r->esq) - altura_no(r->dir);
}

avl rotacao_direita(avl p) {
    avl u = p->esq;
    p->esq = u->dir;
    u->dir = p;

    p->altura = maior(altura_no(p->esq), altura_no(p->dir)) + 1;
    u->altura = maior(altura_no(u->esq), altura_no(u->dir)) + 1;

    return u;
}

avl rotacao_esquerda(avl p) {
    avl u = p->dir;
    p->dir = u->esq;
    u->esq = p;

    p->altura = maior(altura_no(p->esq), altura_no(p->dir)) + 1;
    u->altura = maior(altura_no(u->esq), altura_no(u->dir)) + 1;

    return u;
}

avl rotacao_dupla_direita(avl p) {
    p->esq = rotacao_esquerda(p->esq);
    return rotacao_direita(p);
}

avl cadastrar_dupla_esquerda(avl p) {
    p->dir = rotacao_direita(p->dir);
    return rotacao_esquerda(p);
}

avl insere(avl r, int info) {
    if (r == NULL) {
        avl novo = (avl)malloc(sizeof(struct no));
        novo->info = info;
        novo->esq = NULL;
        novo->dir = NULL;
        novo->altura = 0;
        return novo;
    }

    if (info < r->info)
        r->esq = insere(r->esq, info);
    else if (info > r->info)
        r->dir = insere(r->dir, info);
    else
        return r; 

    r->altura = maior(altura_no(r->esq), altura_no(r->dir)) + 1;

    int fb = fator_balanceamento(r);

    // Caso Esquerda-Esquerda ou Esquerda-Direita
    if (fb > 1) {
        if (fator_balanceamento(r->esq) >= 0)
            return rotacao_direita(r);
        else
            return rotacao_dupla_direita(r);
    }

    // Caso Direita-Direita ou Direita-Esquerda
    if (fb < -1) {
        if (fator_balanceamento(r->dir) <= 0)
            return rotacao_esquerda(r);
        else
            return cadastrar_dupla_esquerda(r);
    }

    return r;
}

void print_inordem(avl r) {
    if (r != NULL) {
        print_inordem(r->esq);
        printf("%d ", r->info);
        print_inordem(r->dir);
    }
}

int main() {
    avl r = NULL;
    r = insere(r, 11);
    r = insere(r, 5);
    r = insere(r, 2);
    r = insere(r, 8);
    r = insere(r, 14);
    r = insere(r, 22);
    r = insere(r, 15);

    printf("In-ordem: ");
    print_inordem(r);
    printf("\n");

    return 0;
}