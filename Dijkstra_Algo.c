#include <stdio.h>
#define MAX_VERTICES 10

int getMinDistance(int isVisited[], int distances[], int numNodes) {
    int minimum = 10000;
    int minIndex = -1;
    
    for (int v = 0; v < numNodes; v++) {
        if (!isVisited[v] && distances[v] < minimum) {
            minimum = distances[v];
            minIndex = v;
        }
    }
    return minIndex;
}

void solveDijkstra(int numNodes, int adjGraph[numNodes][numNodes], int sourceNode) {
    int distances[numNodes];
    int isVisited[numNodes];
    
    for (int i = 0; i < numNodes; i++) {
        distances[i] = 10000;
        isVisited[i] = 0;
    }

    distances[sourceNode] = 0;
    
    for (int i = 1; i < numNodes; i++) {
        int u = getMinDistance(isVisited, distances, numNodes);
        isVisited[u] = 1;

        for (int v = 0; v < numNodes; v++) {
            if (!isVisited[v] && adjGraph[u][v]) {
                if (adjGraph[u][v] + distances[u] < distances[v]) {
                    distances[v] = distances[u] + adjGraph[u][v];
                }
            }
        }
    }

    printf("Node\tShortest Distance from Source\n");
    for (int i = 0; i < numNodes; i++) {
        printf("%d\t%d\n", i, distances[i]);
    }
}

int main() {
    int nodesCount;
    printf("Enter the number of vertices: ");
    scanf("%d", &nodesCount);

    int adjGraph[nodesCount][nodesCount];
    printf("Enter the adjacency matrix (weights):\n");
    
    for (int r = 0; r < nodesCount; r++) {
        for (int c = 0; c < nodesCount; c++) {
            scanf("%d", &adjGraph[r][c]);
        }
    }
    
    solveDijkstra(nodesCount, adjGraph, 0);
    return 0;
}
