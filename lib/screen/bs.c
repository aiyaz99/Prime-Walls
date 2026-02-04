#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define SLEEP_DURATION 1 // Sleep duration in milliseconds

// Function for qsort comparison
int compare(const void* a, const void* b) {
    return ((int)a - (int)b);
}

// Function for binary search
int binarySearch(int* arr, int left, int right, int target) {
    while (left <= right) {
        usleep(SLEEP_DURATION * 1000); // Sleep to simulate delay
        int mid = left + (right - left) / 2;

        if (arr[mid] == target)
            return mid;

        if (arr[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1; // Element not found
}

int main() {
    int size;
    srand(time(0));

    printf("Enter the number of elements: ");
    scanf("%d", &size);

    int* arr = (int*)malloc(size * sizeof(int));

    printf("Array before sorting: ");
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % (size * 10); // Random values
        printf("%d\t", arr[i]);
    }
    printf("\n");

    // Sort the array
    qsort(arr, size, sizeof(int), compare);

    printf("Array after sorting: ");
    for (int i = 0; i < size; i++) {
        printf("%d\t", arr[i]);
    }
    printf("\n");

    int target;
    printf("Enter the target value to search: ");
    scanf("%d", &target);

    // Measure time before search
    clock_t start_time = clock();

    int index = binarySearch(arr, 0, size - 1, target);

    // Measure time after search
    clock_t end_time = clock();

    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    if (index != -1)
        printf("Element found at index: %d\n", index);
    else
        printf("Element not found.\n");

    printf("Time taken for binary search: %f seconds\n", time_taken);

    free(arr);
    return 0;
}