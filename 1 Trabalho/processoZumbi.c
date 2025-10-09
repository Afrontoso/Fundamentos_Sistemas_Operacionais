#include <stdio.h>

int main() {
    int pid, status;
    scanf("%d %d", &pid, &status);
    printf("Processo %d finalizado com status %d\n", pid, status);
    return 0;
}