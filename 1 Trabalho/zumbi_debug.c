#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>

pid_t zumbi_pid = -1;

void signal_handler(int signum) {
    // Para este teste, o handler continua sem fazer nada.
}

int main() {
    signal(SIGUSR1, signal_handler);
    signal(SIGUSR2, signal_handler);

    // Aguarda o primeiro sinal
    printf("Programa iniciado. Aguardando o primeiro sinal para criar o zumbi...\n");
    printf("PID: %d\n", getpid());
    pause();

    // --- AÇÃO APÓS O PRIMEIRO SINAL ---
    printf("Sinal recebido! Criando zumbi...\n");
    zumbi_pid = fork();

    if (zumbi_pid == 0) {
        // Filho: sai imediatamente para virar zumbi.
        exit(0);
    }

    // Pai: Em vez de pausar, vamos dormir por 10 segundos.
    // ESTA É A JANELA PARA VOCÊ VER O ZUMBI!
    printf("Zumbi criado! O pai vai dormir por 10 segundos. Verifique o zumbi agora com 'ps -l'!\n");
    sleep(10);
    
    printf("Pai acordou. Limpando o zumbi...\n");
    waitpid(zumbi_pid, NULL, 0); // Limpa o zumbi após os 10 segundos
    
    printf("Zumbi limpo. Aguardando o último sinal para encerrar...\n");
    // O problema original pedia 3 sinais, mas para este teste simplificado,
    // vamos esperar só mais um para sair.
    pause();

    printf("Sinal final recebido. Encerrando.\n");
    exit(0);
}