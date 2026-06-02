#include <stdio.h>
#define MAX_ITEMS 15

struct KnapsackItem {
    char id;
    int value;
    int weight;
    float valuePerWeight;
} itemsArray[MAX_ITEMS];

void swapItems(struct KnapsackItem *arr, int idx1, int idx2) {
    struct KnapsackItem temp = arr[idx1];
    arr[idx1] = arr[idx2];
    arr[idx2] = temp;
}

int partitionArray(struct KnapsackItem* arr, int startIdx, int endIdx) {
    float pivotRatio = arr[startIdx].valuePerWeight;
    int left = startIdx;
    int right = endIdx;
    
    while (1) {
        while (left <= endIdx && arr[left].valuePerWeight >= pivotRatio) {
            left++;
        }
        while (right >= startIdx && arr[right].valuePerWeight < pivotRatio) {
            right--;
        }
        if (left >= right) {
            break;
        }
        swapItems(arr, left, right);
    }
    swapItems(arr, startIdx, right);
    return right;
}

void doQuickSort(struct KnapsackItem* arr, int startIdx, int endIdx) {
    if (startIdx >= endIdx) {
        return;
    }
    int pivotIdx = partitionArray(arr, startIdx, endIdx);
    doQuickSort(arr, startIdx, pivotIdx - 1);
    doQuickSort(arr, pivotIdx + 1, endIdx);
}

void calculateMaxProfit(struct KnapsackItem* arr, int maxCapacity, int numItems) {
    doQuickSort(arr, 0, numItems - 1);
    float totalProfit = 0.0;
    
    for (int i = 0; i < numItems && maxCapacity > 0; i++) {
        if (maxCapacity - arr[i].weight >= 0) {
            maxCapacity -= arr[i].weight;
            totalProfit += arr[i].value;
        } else {
            totalProfit += maxCapacity * arr[i].valuePerWeight; 
            maxCapacity = 0;
        }
        printf("%c, ", arr[i].id);
    }
    printf("\nTotal Profit = %.2f\n", totalProfit);
}

int main() {
    int totalItems;
    printf("Enter number of items: ");
    scanf("%d", &totalItems);

    printf("Enter weight, profit, and name for each item:\n");
    for (int i = 0; i < totalItems; i++) {
        scanf("%d", &itemsArray[i].weight);
        scanf("%d", &itemsArray[i].value);
        scanf(" %c", &itemsArray[i].id);
        itemsArray[i].valuePerWeight = (float)itemsArray[i].value / itemsArray[i].weight;
    }
    
    int bagCapacity;
    printf("\nEnter knapsack capacity: ");
    scanf("%d", &bagCapacity);
    
    calculateMaxProfit(itemsArray, bagCapacity, totalItems);
    return 0;
}
