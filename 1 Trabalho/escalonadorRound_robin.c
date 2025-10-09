#include <stdio.h>
#include <limits.h>

#define MAX_PROCESSOS 101

typedef struct
{
    int pid;
    long long tempo_total_ms;
    long long tempo_restante_ms;
    long long tempo_finalizacao;
} Processo;

int main()
{
    int N;
    long long T;
    scanf("%d", &N);
    scanf("%lld", &T);

    Processo lista_de_processos[N];
    Processo finalizados_ordenados[N];

    int fila_ativos[MAX_PROCESSOS];
    int inicio_fila = 0;
    int fim_fila = 0;
    int tamanho_fila = 0;

    for (int i = 0; i < N; i++)
    {
        int pid_temp, tempo_s_temp;
        scanf("%d %d", &pid_temp, &tempo_s_temp);

        lista_de_processos[i].pid = pid_temp;
        lista_de_processos[i].tempo_total_ms = (long long)tempo_s_temp * 1000;
        lista_de_processos[i].tempo_restante_ms = lista_de_processos[i].tempo_total_ms;
        lista_de_processos[i].tempo_finalizacao = 0;
        
        fila_ativos[fim_fila] = i;
        fim_fila = (fim_fila + 1) % MAX_PROCESSOS;
        tamanho_fila++;
    }

    long long tempo_global_ms = 0;
    int contador_finalizados = 0;
    
    while (tamanho_fila > 0)
    {
        long long min_restante = LLONG_MAX;
        for (int i = 0; i < tamanho_fila; i++) {
            int idx_circular = (inicio_fila + i) % MAX_PROCESSOS;
            int idx_processo = fila_ativos[idx_circular];
            if (lista_de_processos[idx_processo].tempo_restante_ms < min_restante) {
                min_restante = lista_de_processos[idx_processo].tempo_restante_ms;
            }
        }

        long long rodadas_a_pular = 0;
        if (min_restante > T) {
             rodadas_a_pular = (min_restante - 1) / T;
        }
        
        if (rodadas_a_pular > 0) {
            long long salto_no_tempo = rodadas_a_pular * T;
            for (int i = 0; i < tamanho_fila; i++) {
                int idx_circular = (inicio_fila + i) % MAX_PROCESSOS;
                int idx_processo = fila_ativos[idx_circular];
                lista_de_processos[idx_processo].tempo_restante_ms -= salto_no_tempo;
            }
            tempo_global_ms += salto_no_tempo * tamanho_fila;
        }
        
        int num_a_processar = tamanho_fila;
        for (int i = 0; i < num_a_processar; i++) {
            int idx_atual = fila_ativos[inicio_fila];
            inicio_fila = (inicio_fila + 1) % MAX_PROCESSOS;
            tamanho_fila--;
            
            Processo *p = &lista_de_processos[idx_atual];
            
            if (p->tempo_restante_ms <= T) {
                tempo_global_ms += p->tempo_restante_ms;
                p->tempo_finalizacao = tempo_global_ms;
                p->tempo_restante_ms = 0;
                finalizados_ordenados[contador_finalizados++] = *p;
            } else {
                tempo_global_ms += T;
                p->tempo_restante_ms -= T;
                
                fila_ativos[fim_fila] = idx_atual;
                fim_fila = (fim_fila + 1) % MAX_PROCESSOS;
                tamanho_fila++;
            }
        }
    }
    
    for (int i = 0; i < N; i++)
    {
        printf("%d (%lld)\n", finalizados_ordenados[i].pid, finalizados_ordenados[i].tempo_finalizacao);
    }

    return 0;
}