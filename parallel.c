#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 4

typedef struct {
    int *arr;
    int left;
    int right;
    int depth;
} ThreadData;

void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    i = j = 0;
    k = left;

    while (i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void *parallelMergeSort(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int left = data->left;
    int right = data->right;

    if (left < right) {
        int mid = left + (right - left) / 2;

        if (data->depth < MAX_THREADS) {
            pthread_t t1, t2;

            ThreadData leftData = {data->arr, left, mid, data->depth + 1};
            ThreadData rightData = {data->arr, mid + 1, right, data->depth + 1};

            pthread_create(&t1, NULL, parallelMergeSort, &leftData);
            pthread_create(&t2, NULL, parallelMergeSort, &rightData);

            pthread_join(t1, NULL);
            pthread_join(t2, NULL);
        } else {
            ThreadData leftData = {data->arr, left, mid, data->depth};
            ThreadData rightData = {data->arr, mid + 1, right, data->depth};

            parallelMergeSort(&leftData);
            parallelMergeSort(&rightData);
        }

        merge(data->arr, left, mid, right);
    }

    return NULL;
}

int main() {
    int n = 100000;
    int *arr = malloc(n * sizeof(int));

    srand(time(NULL));
    for (int i = 0; i < n; i++)
        arr[i] = rand();

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    ThreadData data = {arr, 0, n - 1, 0};
    parallelMergeSort(&data);

    clock_gettime(CLOCK_MONOTONIC, &end);

    double time_taken =
        (end.tv_sec - start.tv_sec) +
        (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Parallel Merge Sort Time: %f seconds\n", time_taken);

    free(arr);
    return 0;
}

