#include <stdlib.h>
#include <stdio.h>
#include <time.h>

void combineArrays(int startIdx, int midIdx, int endIdx, int *arrayPtr) {
    int leftIdx = startIdx;
    int rightIdx = midIdx + 1;
    int tempIdx = startIdx;
    int tempArray[endIdx + 1];
    
    while (leftIdx <= midIdx && rightIdx <= endIdx) {
        if (arrayPtr[leftIdx] < arrayPtr[rightIdx]) {
            tempArray[tempIdx++] = arrayPtr[leftIdx++];
        } else {
            tempArray[tempIdx++] = arrayPtr[rightIdx++];
        }
    }

    while (leftIdx <= midIdx) {
        tempArray[tempIdx++] = arrayPtr[leftIdx++];
    }
    
    while (rightIdx <= endIdx) {
        tempArray[tempIdx++] = arrayPtr[rightIdx++];
    }

    for (int i = startIdx; i <= endIdx; i++) {
        arrayPtr[i] = tempArray[i];
    }
}

void doMergeSort(int startIdx, int endIdx, int *arrayPtr) {
    if (startIdx == endIdx) {
        return;
    }

    int midIdx = (startIdx + endIdx) / 2;
    doMergeSort(startIdx, midIdx, arrayPtr);
    doMergeSort(midIdx + 1, endIdx, arrayPtr);
    combineArrays(startIdx, midIdx, endIdx, arrayPtr);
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
    doMergeSort(0, numElements - 1, dataArray);
    double endTime = clock();
    
    double elapsed_time = (endTime - startTime) / CLOCKS_PER_SEC;
    printf("\nExecution Time: %.4f ms\n", elapsed_time * 1000);
    
    return 0;
}
