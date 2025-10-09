#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>

// Variável global para armazenar o PID do processo zumbi.
pid_t zumbi_pid = -1;

void signal_handler(int signum) {
    // Nenhuma lógica é necessária aqui.
}

int main() {
    // 1. Instalar os tratadores de sinais.
    signal(SIGUSR1, signal_handler);
    signal(SIGUSR2, signal_handler);

    // 2. O programa deve receber exatamente 3 sinais.
    for (int i = 0; i < 3; i++) {
        
        // Aguarda a chegada de um sinal.
        pause();

        switch (i) {
            case 0: // Após o primeiro sinal: Criar zumbi.
                zumbi_pid = fork();

                if (zumbi_pid < 0) {
                    // Falha na criação do filho.
                    exit(1);
                }
                
                if (zumbi_pid == 0) {
                    // Processo Filho: sai imediatamente para virar zumbi.
                    exit(0);
                }
                
                // Processo Pai: continua sem chamar waitpid().
                break;

            case 1: // Após o segundo sinal: Limpar zumbi.
                if (zumbi_pid > 0) {
                    waitpid(zumbi_pid, NULL, 0);
                    zumbi_pid = -1;
                }
                break;

            case 2: // Após o terceiro sinal: Preparar para encerrar.
                // Nenhuma ação necessária, o loop terminará.
                break;
        }
    }

    // Encerrar com sucesso após o ciclo completo.
    exit(0);
}