#include <stdio.h>
#define MAX_NODES 10
#define INF_VAL 99999

int getMinimum(int val1, int val2) {
    if (val1 < val2) {
        return val1;
    }
    return val2;
}

void computeFloydWarshall(int distMatrix[MAX_NODES][MAX_NODES], int numVertices) {
    for (int k = 0; k < numVertices; k++) {
        for (int i = 0; i < numVertices; i++) {
            for (int j = 0; j < numVertices; j++) {
                distMatrix[i][j] = getMinimum(distMatrix[i][j], distMatrix[i][k] + distMatrix[k][j]);
            }
        }
    }
   
    printf("\nAll-Pairs Shortest Paths:\n");
    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            if (distMatrix[i][j] == INF_VAL) {
                printf("INF\t");
            } else {
                printf("%d\t", distMatrix[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    int adjMatrix[MAX_NODES][MAX_NODES];
    int totalNodes;
    
    printf("Enter the total number of nodes: ");
    scanf("%d", &totalNodes);
    
    printf("Enter the distance matrix (-1 for infinity):\n");
    for (int row = 0; row < totalNodes; row++) {
        for (int col = 0; col < totalNodes; col++) {
            int weight;
            scanf("%d", &weight);
            if (weight == -1) {
                adjMatrix[row][col] = INF_VAL;
            } else {
                adjMatrix[row][col] = weight;
            }
        }
    }
    
    computeFloydWarshall(adjMatrix, totalNodes);
    return 0;
}
