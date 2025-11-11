#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

void *thread_function(void *arg) {
    int thread_num = *(int *)arg;
    pthread_t tid = pthread_self();
    
    printf("Thread %d is running (TID: %lu)\n", thread_num, (unsigned long)tid);
    
    free(arg);
    
    return NULL;
}

int main() {
    pthread_t threads[3];
    int i;
    int *thread_num;
    int ret;
    
    printf("Main thread starting...\n");
    
    for (i = 0; i < 3; i++) {
        thread_num = (int *)malloc(sizeof(int));
        if (thread_num == NULL) {
            perror("malloc");
            exit(1);
        }
        *thread_num = i + 1;
        
        ret = pthread_create(&threads[i], NULL, thread_function, thread_num);
        if (ret != 0) {
            errno = ret;
            perror("pthread_create");
            exit(1);
        }
        
        printf("Created thread %d\n", i + 1);
    }
    
    for (i = 0; i < 3; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret != 0) {
            errno = ret;
            perror("pthread_join");
            exit(1);
        }
        printf("Thread %d has completed\n", i + 1);
    }
    
    printf("All threads have completed. Main thread exiting.\n");
    
    return 0;
}


