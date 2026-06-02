#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void performHeapify(int array[], int size, int rootIdx) {
    int largestIdx = rootIdx;
    int leftChild = 2 * rootIdx + 1;
    int rightChild = 2 * rootIdx + 2;

    if (leftChild < size && array[leftChild] > array[largestIdx]) {
        largestIdx = leftChild;
    }
    if (rightChild < size && array[rightChild] > array[largestIdx]) {
        largestIdx = rightChild;
    }
    
    if (largestIdx != rootIdx) {
        int tempSwap = array[rootIdx];
        array[rootIdx] = array[largestIdx];
        array[largestIdx] = tempSwap;
        
        performHeapify(array, size, largestIdx);
    }
}

void doHeapSort(int array[], int size) {
    // Build max heap
    for (int i = size / 2 - 1; i >= 0; i--) {
        performHeapify(array, size, i);
    }
    
    // Extract elements from heap
    for (int i = size - 1; i > 0; i--) {
        int tempSwap = array[0];
        array[0] = array[i];
        array[i] = tempSwap;
        
        performHeapify(array, i, 0);
    }
}

int main() {
    int numElements;
    printf("Enter the number of elements to sort: ");
    scanf("%d", &numElements);
    
    if (numElements <= 0) {
        printf("Error: Invalid number of elements.\n");
        return 1;
    }
    
    int *dataArray = (int *)malloc(numElements * sizeof(int));
    if (dataArray == NULL) {
        printf("Error: Memory allocation failed.\n");
        return 1;
    }
    
    // Generate random elements
    for (int i = 0; i < numElements; i++) {
        dataArray[i] = rand();
    }
    
    clock_t startTime = clock();
    doHeapSort(dataArray, numElements);
    clock_t endTime = clock();
    
    double elapsed_time = (double)(endTime - startTime) / CLOCKS_PER_SEC;
    
    printf("\n\nExecution Time: %.3f ms\n", elapsed_time * 1000);
    
    free(dataArray); 
    return 0;
}
