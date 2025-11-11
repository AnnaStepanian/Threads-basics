#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

typedef struct {
    int *array;
    int start;
    int end;
    int thread_id;
} thread_data_t;

void *calculate_sum(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    int sum = 0;
    
    for (int i = data->start; i < data->end; i++) {
        sum += data->array[i];
    }
    
    printf("Thread %d: Sum of elements [%d-%d] = %d\n", 
           data->thread_id, data->start, data->end - 1, sum);
    
    free(data);
    
    return NULL;
}

int main() {
    int array[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int array_size = sizeof(array) / sizeof(array[0]);
    int half_size = array_size / 2;
    
    pthread_t threads[2];
    int ret;
    
    printf("Array: ");
    for (int i = 0; i < array_size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    
    thread_data_t *data1 = (thread_data_t *)malloc(sizeof(thread_data_t));
    if (data1 == NULL) {
        perror("malloc");
        exit(1);
    }
    data1->array = array;
    data1->start = 0;
    data1->end = half_size;
    data1->thread_id = 1;
    
    thread_data_t *data2 = (thread_data_t *)malloc(sizeof(thread_data_t));
    if (data2 == NULL) {
        perror("malloc");
        exit(1);
    }
    data2->array = array;
    data2->start = half_size;
    data2->end = array_size;
    data2->thread_id = 2;
    
    ret = pthread_create(&threads[0], NULL, calculate_sum, data1);
    if (ret != 0) {
        errno = ret;
        perror("pthread_create");
        exit(1);
    }
    
    ret = pthread_create(&threads[1], NULL, calculate_sum, data2);
    if (ret != 0) {
        errno = ret;
        perror("pthread_create");
        exit(1);
    }
    
    ret = pthread_join(threads[0], NULL);
    if (ret != 0) {
        errno = ret;
        perror("pthread_join");
        exit(1);
    }
    
    ret = pthread_join(threads[1], NULL);
    if (ret != 0) {
        errno = ret;
        perror("pthread_join");
        exit(1);
    }
    
    return 0;
}

