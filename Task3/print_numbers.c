#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

void *print_numbers(void *arg) {
    int thread_id = *(int *)arg;
    pthread_t tid = pthread_self();
    
    for (int i = 1; i <= 5; i++) {
        printf("Thread %d (TID: %lu): %d\n", thread_id, (unsigned long)tid, i);
    }
    
    free(arg);
    
    return NULL;
}

int main() {
    pthread_t threads[3];
    int *thread_id;
    int ret;
    
    for (int i = 0; i < 3; i++) {
        thread_id = (int *)malloc(sizeof(int));
        if (thread_id == NULL) {
            perror("malloc");
            exit(1);
        }
        *thread_id = i + 1;
        
        ret = pthread_create(&threads[i], NULL, print_numbers, thread_id);
        if (ret != 0) {
            errno = ret;
            perror("pthread_create");
            exit(1);
        }
    }
    
    for (int i = 0; i < 3; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret != 0) {
            errno = ret;
            perror("pthread_join");
            exit(1);
        }
    }
    
    return 0;
}


