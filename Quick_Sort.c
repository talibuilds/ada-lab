#include <stdlib.h>
#include <stdio.h>
#include <time.h>

void swapElements(int array[], int idx1, int idx2) {
    int tempVal = array[idx1];
    array[idx1] = array[idx2];
    array[idx2] = tempVal;
}

int partitionArray(int array[], int startIdx, int endIdx) {
    int pivotVal = array[startIdx];
    int left = startIdx;
    int right = endIdx;
    
    while (1) {
        while (left <= endIdx && array[left] <= pivotVal) {
            left++;
        }
        while (right >= startIdx && array[right] > pivotVal) {
            right--;
        }
        
        if (left >= right) {
            break;
        }
        swapElements(array, left, right);
    }
    swapElements(array, startIdx, right);
    return right;
}

void doQuickSort(int array[], int startIdx, int endIdx) {
    if (startIdx >= endIdx) {
        return;
    }
    
    int partitionIdx = partitionArray(array, startIdx, endIdx);
    doQuickSort(array, startIdx, partitionIdx - 1);
    doQuickSort(array, partitionIdx + 1, endIdx);
}

int main() {
    int numElements;
    printf("Enter number of elements: ");
    scanf("%d", &numElements);
    
    int dataArray[numElements];
    
    for (int i = 0; i < numElements; i++) {
        dataArray[i] = rand();
    }
    
    double startTime = clock();
    doQuickSort(dataArray, 0, numElements - 1);
    double endTime = clock();
    
    double elapsed_time = (endTime - startTime) / CLOCKS_PER_SEC;
    printf("\nExecution Time: %.4f ms\n", elapsed_time * 1000);
    
    return 0;
}
