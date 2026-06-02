#include <stdio.h>
#include <stdlib.h>

int boardPositions[20];
int totalSolutions = 0;

int isValidPosition(int currentRow, int colToPlace) {
    for (int j = 1; j < currentRow; j++) {
        if (boardPositions[j] == colToPlace || abs(j - currentRow) == abs(boardPositions[j] - colToPlace)) {
            return 0;
        }
    }
    return 1;
}

void solveNQueens(int currentRow, int boardSize) {
    for (int i = 1; i <= boardSize; i++) {
        if (isValidPosition(currentRow, i)) {
            boardPositions[currentRow] = i;
            
            if (currentRow == boardSize) {
                totalSolutions++;
                printf("\nArrangement %d:\n", totalSolutions);

                for (int r = 1; r <= boardSize; r++) {
                    for (int c = 1; c <= boardSize; c++) {
                        if (boardPositions[r] == c) {
                            printf("Q ");
                        } else {
                            printf(". ");
                        }
                    }
                    printf("\n");
                }
            } else {
                solveNQueens(currentRow + 1, boardSize);
            }
        }
    }
}

int main() {
    int queensCount;
    printf("Enter the number of queens to place: ");
    scanf("%d", &queensCount);
    
    solveNQueens(1, queensCount);
    printf("\nTotal possible arrangements = %d\n", totalSolutions);
    
    return 0;
}
