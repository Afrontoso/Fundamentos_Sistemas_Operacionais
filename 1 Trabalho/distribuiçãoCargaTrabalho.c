#include <pthread.h>

int count = 0;
pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER;

struct thread_arg {
    int vezes;
};

void *thread_func(void *arg)
{
    struct thread_arg *t_arg = (struct thread_arg *)arg;
    int jobs_a_fazer = t_arg -> vezes;

    for (int i = 0; i < jobs_a_fazer; i++)
    {
        int meu_id_de_trabalho;
        //SEÇÃO CRÍTICA
        pthread_mutex_lock(&mut);

        meu_id_de_trabalho = count++;

        pthread_mutex_unlock(&mut);
        work(meu_id_de_trabalho);
    }
    return NULL;
}