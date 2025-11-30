#include <stdio.h>
#include <stdlib.h>

#define MAX_PAG 2000005

typedef struct No{
    int id;
    struct No *ant;
    struct No *prox;
}No;

No* tabela[MAX_PAG];

No *cab = NULL;
No *cau = NULL;

int tam = 0;
int capMAx = 0;

No* criarNo(int id){
    No* novo = (No*) malloc(sizeof(No));
    novo->id = id;
    novo->ant = NULL;
    return novo;
}

void desconecNo(No* no){
    if(no->ant != NULL){
        no->ant->prox = no->prox;
    } else{
        cab = no->prox;
    }

    if(no->prox != NULL){
        no->prox->ant = no->ant;
    } else{
        cau = no->ant;
    }
    no->prox = NULL;
    no->ant = NULL;
}

void inserirCab(No* no){
    no->prox = cab;
    no->ant = NULL;

    if(cab != NULL){
        cab -> ant = no;
    }
    cab = no;
    if(cau == NULL){
        cau = cab;
    }
}

void remover(){
    if(cau == NULL) return;

    No* lru = cau;
    tabela[lru->id] = NULL;

    if(cau->ant != NULL){
        cau = cau->ant;
        cau->prox = NULL;
    } else{
        cab = NULL;
        cau = NULL;
    }

    free(lru);
    tam--;
}

int main(){
    int N;

    if(scanf("%d %d", &capMAx , &N) != 2) return 0;

    int pagID;
    int page_faults = 0;

    for(int i = 0; i < N; i++){
        scanf("%d", &pagID);

        if(pagID < 0 || pagID >= MAX_PAG) continue;

        No* noExiste = tabela[pagID];

        if(noExiste != NULL){
            desconecNo(noExiste);
            inserirCab(noExiste);
        } else{
            page_faults++;

            if(tam == capMAx){
                remover();
            }

            No* novoNo = criarNo(pagID);
            inserirCab(novoNo);

            tabela[pagID] = novoNo;
            tam++;
        }
    }
    printf("%d\n", page_faults);

    while (cab != NULL){
        No* temp = cab;
        cab = cab->prox;
        free(temp);
    }
    
    return 0;
}