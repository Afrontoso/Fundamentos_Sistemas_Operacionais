#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int *instrucoes;
    int i;
    int total_instrucoes;
} Processo;

typedef struct No {
    Processo dado;
    struct No *prox;
} No;

typedef struct {
    No *inicio;
    No *fim;
} Fila;

void inicializar(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

void inserir(Fila *f, Processo p_dado) {
    No *novo = (No*) malloc(sizeof(No));
    novo->dado = p_dado;
    novo->prox = NULL;

    if (f->inicio == NULL) {
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    int *t = (int*) malloc(N * sizeof(int));
    for (int i = 0; i < N; i++) {
        scanf("%d", &t[i]);
    }

    Fila f;
    inicializar(&f);

    for (int i = 0; i < N; i++) {
        Processo p;
        p.id = i + 1;
        p.i = 0;
        p.total_instrucoes = t[i];
        
        p.instrucoes = (int*) malloc(p.total_instrucoes * sizeof(int));
        for (int j = 0; j < p.total_instrucoes; j++) {
            scanf("%d", &p.instrucoes[j]);
        }
        
        inserir(&f, p);
    }
    
    free(t);
    int tempo_total = 0;

    while (f.inicio != NULL) {
        No *p_no = f.inicio;
        f.inicio = p_no->prox;
        
        if (f.inicio == NULL) {
            f.fim = NULL;
        }

        p_no->prox = NULL; 

        while (p_no->dado.i < p_no->dado.total_instrucoes && 
               p_no->dado.instrucoes[p_no->dado.i] == 0) {
            
            tempo_total += 10; 
            p_no->dado.i++; 
        }

        if (p_no->dado.i == p_no->dado.total_instrucoes) {
            printf("%d (%d)\n", p_no->dado.id, tempo_total);
            free(p_no->dado.instrucoes); 
            free(p_no);
        } else {
            p_no->dado.instrucoes[p_no->dado.i] = 0;
            
            if (f.inicio == NULL) {
                f.inicio = p_no;
                f.fim = p_no;
            } else {
                f.fim->prox = p_no;
                f.fim = p_no;
            }
        }
    }

    return 0;
}