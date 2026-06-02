#include <stdio.h>
#define MAX_SIZE 100
#define INF_VAL 999999

int parentNode[MAX_SIZE];

int findRoot(int vertex) {
    while (parentNode[vertex]) {
        vertex = parentNode[vertex];
    }
    return vertex;
}

void findKruskalMST(int adjMatrix[MAX_SIZE][MAX_SIZE], int numVertices) {
    int edgeCount = 0;
    int totalMinCost = 0;

    while (edgeCount < numVertices - 1) {
        int minWeight = INF_VAL;
        int nodeU = -1;
        int nodeV = -1;

        for (int i = 0; i < numVertices; i++) {
            for (int j = 0; j < numVertices; j++) {
                if (adjMatrix[i][j] < minWeight) {
                    minWeight = adjMatrix[i][j];
                    nodeU = i;
                    nodeV = j;
                }
            }
        }

        int rootU = findRoot(nodeU);
        int rootV = findRoot(nodeV);

        if (rootU != rootV) {
            parentNode[rootV] = rootU;
            printf("%d - %d : %d\n", nodeU, nodeV, minWeight);
            totalMinCost += minWeight;
            edgeCount++;
        }

        adjMatrix[nodeU][nodeV] = adjMatrix[nodeV][nodeU] = INF_VAL;
    }

    printf("Total Minimum Cost = %d\n", totalMinCost);
}

int main() {
    int numNodes;
    int costMatrix[MAX_SIZE][MAX_SIZE];

    printf("Enter the total number of vertices: ");
    scanf("%d", &numNodes);

    printf("Enter the adjacency matrix:\n");
    for (int r = 0; r < numNodes; r++) {
        for (int c = 0; c < numNodes; c++) {
            scanf("%d", &costMatrix[r][c]);
            if (r == c || costMatrix[r][c] == 0) {
                costMatrix[r][c] = INF_VAL;
            }
        }
    }

    findKruskalMST(costMatrix, numNodes);
    return 0;
}
