#include <stdio.h>
#define MAX_NODES 10

int adjGraph[MAX_NODES][MAX_NODES];
int inDegree[MAX_NODES];
int queue[MAX_NODES];
int totalNodes;

void performTopologicalSort() {
    int qFront = 0, qRear = 0;
    int processedCount = 0;
    
    // Calculate in-degree for all vertices
    for (int i = 0; i < totalNodes; i++) {
        inDegree[i] = 0;
        for (int j = 0; j < totalNodes; j++) {
            inDegree[i] += adjGraph[j][i];
        }
    }
    
    // Enqueue vertices with in-degree 0
    for (int i = 0; i < totalNodes; i++) {
        if (inDegree[i] == 0) {
            queue[qRear++] = i;
        }
    }
        
    printf("Topological Sort Order: ");
    while (qFront < qRear) {
        int currentNode = queue[qFront++];
        printf("%d ", currentNode);
        processedCount++;
        
        // Decrease in-degree of neighbors
        for (int i = 0; i < totalNodes; i++) {
            if (adjGraph[currentNode][i] == 1) {
                inDegree[i]--;
                if (inDegree[i] == 0) {
                    queue[qRear++] = i;
                }
            }
        }
    }

    if (processedCount != totalNodes) {
        printf("\nError: The graph contains a cycle.\n");
    } else {
        printf("\n");
    }
}

int main() {
    printf("Enter the number of vertices: ");
    scanf("%d", &totalNodes);

    printf("Enter the adjacency matrix (0s and 1s):\n");
    for (int row = 0; row < totalNodes; row++) {
        for (int col = 0; col < totalNodes; col++) {
            scanf("%d", &adjGraph[row][col]);
        }
    }

    performTopologicalSort();

    return 0;
}
