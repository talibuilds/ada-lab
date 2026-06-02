#include <stdio.h>
#define MAX_VERTICES 100
#define INF_VAL 999999

void findPrimsMST(int adjMatrix[MAX_VERTICES][MAX_VERTICES], int numNodes) {
    int isVisited[MAX_VERTICES] = {0};
    int totalMinCost = 0;
    int edgeCount = 0;
    
    isVisited[0] = 1; // Start from the first node

    while (edgeCount < numNodes - 1) {
        int minWeight = INF_VAL;
        int nodeU = -1;
        int nodeV = -1;
        
        for (int i = 0; i < numNodes; i++) {
            if (isVisited[i]) {
                for (int j = 0; j < numNodes; j++) {
                    if (!isVisited[j] && adjMatrix[i][j] < minWeight) {
                        minWeight = adjMatrix[i][j];
                        nodeU = i;
                        nodeV = j;
                    }
                }
            }
        }

        printf("%d - %d : %d\n", nodeU, nodeV, minWeight);
        totalMinCost += minWeight;
        isVisited[nodeV] = 1;
        edgeCount++;
    }
    printf("Total Minimum Cost = %d\n", totalMinCost);
}

int main() {
    int numNodes;
    int costMatrix[MAX_VERTICES][MAX_VERTICES];
    
    printf("Enter the number of vertices: ");
    scanf("%d", &numNodes);
    
    printf("Enter the adjacency matrix (weights):\n");
    for (int r = 0; r < numNodes; r++) {
        for (int c = 0; c < numNodes; c++) {
            scanf("%d", &costMatrix[r][c]);
            if (r != c && costMatrix[r][c] == 0) {
                costMatrix[r][c] = INF_VAL;
            }
        }
    }

    findPrimsMST(costMatrix, numNodes);
    return 0;
}
