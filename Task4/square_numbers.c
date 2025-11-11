#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

void *calculate_square(void *arg) {
    int num = *(int *)arg;
    int square = num * num;
    
    printf("Square of %d is %d\n", num, square);
    
    free(arg);
    
    return NULL;
}

int main() {
    int array[] = {1, 2, 3, 4, 5};
    int array_size = sizeof(array) / sizeof(array[0]);
    
    pthread_t *threads = (pthread_t *)malloc(array_size * sizeof(pthread_t));
    if (threads == NULL) {
        perror("malloc");
        exit(1);
    }
    
    int *num_ptr;
    int ret;
    
    for (int i = 0; i < array_size; i++) {
        num_ptr = (int *)malloc(sizeof(int));
        if (num_ptr == NULL) {
            perror("malloc");
            exit(1);
        }
        *num_ptr = array[i];
        
        ret = pthread_create(&threads[i], NULL, calculate_square, num_ptr);
        if (ret != 0) {
            errno = ret;
            perror("pthread_create");
            exit(1);
        }
    }
    
    for (int i = 0; i < array_size; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret != 0) {
            errno = ret;
            perror("pthread_join");
            exit(1);
        }
    }
    
    free(threads);
    
    return 0;
}

