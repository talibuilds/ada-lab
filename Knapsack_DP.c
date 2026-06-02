#include <stdio.h>

// Function to find the maximum of two integers
int findMax(int num1, int num2) {
    if (num1 > num2) {
        return num1;
    }
    return num2;
}

int solveKnapsack(int maxCapacity, int weights[], int values[], int totalItems) {
    int memo[totalItems + 1][maxCapacity + 1];
    
    for (int i = 0; i <= totalItems; i++) {
        for (int w = 0; w <= maxCapacity; w++) {
            if (i == 0 || w == 0) {
                memo[i][w] = 0;
            } else if (weights[i - 1] <= w) {
                int includeItem = values[i - 1] + memo[i - 1][w - weights[i - 1]];
                int excludeItem = memo[i - 1][w];
                memo[i][w] = findMax(includeItem, excludeItem);
            } else {
                memo[i][w] = memo[i - 1][w];
            }
        }
    }
    
    // Print the DP table
    for (int i = 0; i <= totalItems; i++) {
        for (int w = 0; w <= maxCapacity; w++) {
            printf("%d\t", memo[i][w]);
        }
        printf("\n");
    }
    
    return memo[totalItems][maxCapacity];
}

int main() {
    int numItems, capacity;
    
    printf("Enter the number of items: ");
    scanf("%d", &numItems);
    
    printf("Enter the maximum capacity of the knapsack: ");
    scanf("%d", &capacity);
    
    int itemValues[numItems];
    int itemWeights[numItems];
    
    printf("Enter weight and value for each of the %d items:\n", numItems);
    for (int i = 0; i < numItems; i++) {
        scanf("%d %d", &itemWeights[i], &itemValues[i]);
    }
    
    int maxProfit = solveKnapsack(capacity, itemWeights, itemValues, numItems);
    printf("Result = %d\n", maxProfit);
    
    return 0;
}
