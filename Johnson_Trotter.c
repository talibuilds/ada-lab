#include <stdio.h>

int findMobileElement(int perm[], int dir[], int size) {
    int maxMobile = 0;
    
    for (int i = 0; i < size; i++) {
        // Pointing left
        if (dir[i] == -1 && i > 0 && perm[i] > perm[i - 1] && perm[i] > maxMobile) {
            maxMobile = perm[i];
        }
        // Pointing right
        if (dir[i] == 1 && i < size - 1 && perm[i] > perm[i + 1] && perm[i] > maxMobile) {
            maxMobile = perm[i];
        }
    }
    return maxMobile;
}

int main() {
    int totalElements;
    int perm[15], dir[15];
    int pos, nextPos, tempVal;
    
    printf("Enter number of elements (n): ");
    scanf("%d", &totalElements);
    
    for (int i = 0; i < totalElements; i++) {
        perm[i] = i + 1;
        dir[i] = -1; // -1 means left, 1 means right
    }

    while (1) {
        // Print current permutation
        for (int i = 0; i < totalElements; i++) {
            printf("%d ", perm[i]);
        }
        printf("\n");
        
        int mobileElem = findMobileElement(perm, dir, totalElements);
        if (mobileElem == 0) {
            break; // No mobile element found, terminate
        }
            
        for (int i = 0; i < totalElements; i++) {
            if (perm[i] == mobileElem) {
                pos = i;
            }
        }
            
        nextPos = pos + dir[pos];
        
        // Swap elements
        tempVal = perm[pos];
        perm[pos] = perm[nextPos];
        perm[nextPos] = tempVal;

        // Swap directions
        tempVal = dir[pos];
        dir[pos] = dir[nextPos];
        dir[nextPos] = tempVal;

        // Reverse direction of all elements greater than mobile element
        for (int i = 0; i < totalElements; i++) {
            if (perm[i] > mobileElem) {
                dir[i] = -dir[i];
            }
        }
    }
    return 0;
}
