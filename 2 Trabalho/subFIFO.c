#include <stdio.h>
#include <stdlib.h>

#define MAX_PAG 2000005

int main() {
    int Q, N;
    
    if (scanf("%d %d", &Q, &N) != 2) return 0;

    int *ram = (int*) malloc(Q * sizeof(int));
    
    char *neMemoria = (char*) calloc(MAX_PAG, sizeof(char));

    for(int i = 0; i < Q; i++) {
        ram[i] = -1;
    }

    int ptr = 0;
    int page_faults = 0;
    int pag;

    for (int i = 0; i < N; i++) {
        scanf("%d", &pag);

        if (pag < 0 || pag >= MAX_PAG) continue;
        
        if (neMemoria[pag]) {
            continue;
        } else {
            page_faults++;

            int pagSai = ram[ptr];

            if (pagSai != -1) {
                neMemoria[pagSai] = 0;
            }

            ram[ptr] = pag;
        
            neMemoria[pag] = 1;

            ptr = (ptr + 1) % Q;
        }
    }

    printf("%d\n", page_faults);

    free(ram);
    free(neMemoria);

    return 0;
}