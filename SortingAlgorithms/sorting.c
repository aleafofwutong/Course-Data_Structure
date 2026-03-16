/*
 * Common sorting algorithms in C
 *
 * Implemented:
 *   1. Bubble Sort    O(n^2) average / worst
 *   2. Selection Sort O(n^2) average / worst
 *   3. Insertion Sort O(n^2) average / worst, O(n) best
 *   4. Merge Sort     O(n log n) average / worst
 *   5. Quick Sort     O(n log n) average, O(n^2) worst
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Utilities                                                           */
/* ------------------------------------------------------------------ */

static void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

static void print_array(const int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1)
            printf(" ");
    }
    printf("\n");
}

/* ------------------------------------------------------------------ */
/* 1. Bubble Sort                                                      */
/* ------------------------------------------------------------------ */
void bubble_sort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped)   /* already sorted */
            break;
    }
}

/* ------------------------------------------------------------------ */
/* 2. Selection Sort                                                   */
/* ------------------------------------------------------------------ */
void selection_sort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx])
                min_idx = j;
        }
        if (min_idx != i)
            swap(&arr[i], &arr[min_idx]);
    }
}

/* ------------------------------------------------------------------ */
/* 3. Insertion Sort                                                   */
/* ------------------------------------------------------------------ */
void insertion_sort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

/* ------------------------------------------------------------------ */
/* 4. Merge Sort                                                       */
/* ------------------------------------------------------------------ */
static void merge(int *arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));
    if (!L || !R) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    memcpy(L, arr + left,      n1 * sizeof(int));
    memcpy(R, arr + mid + 1,   n2 * sizeof(int));

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

static void merge_sort_helper(int *arr, int left, int right) {
    if (left >= right)
        return;
    int mid = left + (right - left) / 2;
    merge_sort_helper(arr, left, mid);
    merge_sort_helper(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void merge_sort(int *arr, int n) {
    if (n > 1)
        merge_sort_helper(arr, 0, n - 1);
}

/* ------------------------------------------------------------------ */
/* 5. Quick Sort                                                       */
/* ------------------------------------------------------------------ */
static int partition(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

static void quick_sort_helper(int *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_helper(arr, low, pi - 1);
        quick_sort_helper(arr, pi + 1, high);
    }
}

void quick_sort(int *arr, int n) {
    if (n > 1)
        quick_sort_helper(arr, 0, n - 1);
}

/* ------------------------------------------------------------------ */
/* Main: demonstrate all sorting algorithms                           */
/* ------------------------------------------------------------------ */
int main(void) {
    int original[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(original) / sizeof(original[0]);
    int arr[7];

    printf("Original:        ");
    print_array(original, n);

    memcpy(arr, original, sizeof(original));
    bubble_sort(arr, n);
    printf("Bubble Sort:     ");
    print_array(arr, n);

    memcpy(arr, original, sizeof(original));
    selection_sort(arr, n);
    printf("Selection Sort:  ");
    print_array(arr, n);

    memcpy(arr, original, sizeof(original));
    insertion_sort(arr, n);
    printf("Insertion Sort:  ");
    print_array(arr, n);

    memcpy(arr, original, sizeof(original));
    merge_sort(arr, n);
    printf("Merge Sort:      ");
    print_array(arr, n);

    memcpy(arr, original, sizeof(original));
    quick_sort(arr, n);
    printf("Quick Sort:      ");
    print_array(arr, n);

    return 0;
}
