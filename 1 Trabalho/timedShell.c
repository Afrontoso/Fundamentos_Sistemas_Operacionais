#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/time.h>

int status_code;

int main(void) {
    char program_path[255];
    char program_arg[255];
    pid_t process_id = 1;
    struct timeval start_time, end_time, total_start, total_end;
    double total_sum = 0;
    int exit_code;

    gettimeofday(&total_start, NULL);

    while (scanf("%s %s", program_path, program_arg) != EOF) {
        fflush(stdout);
        process_id = fork();
        gettimeofday(&start_time, NULL);
        
        if (process_id == 0) {
            execl(program_path, program_path, program_arg, NULL);
            if (strcmp(strerror(errno), "Success") != 0)
                printf("> Erro: %s\n", strerror(errno));
            fflush(stdout);
            status_code = errno;
            fclose(stdin);
            exit(errno);
        }
        else {
            waitpid(process_id, &exit_code, WUNTRACED);
            status_code = WEXITSTATUS(exit_code);

            gettimeofday(&end_time, NULL);
            
            double execution_time = (end_time.tv_sec - start_time.tv_sec) + 1e-6 * (end_time.tv_usec - start_time.tv_usec);
            printf("> Demorou %.1lf segundos, retornou %i\n", execution_time, status_code);
            fflush(stdout);
        }
    }
    
    gettimeofday(&total_end, NULL);

    double total_execution_time = (total_end.tv_sec - total_start.tv_sec) + 1e-6 * (total_end.tv_usec - total_start.tv_usec);
    if (process_id != 0) 
        printf(">> O tempo total foi de %.1lf segundos\n", total_execution_time);

    return 0;
}