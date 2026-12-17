#include <stdio.h>

void shellSort(int* data, int len) {
    for (int gap = len / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < len; i++) {
            int temp = data[i];
            int j;
            for (j = i; j >= gap && data[j - gap] > temp; j -= gap) {
                data[j] = data[j - gap];
            }
            data[j] = temp;
        }
    }
}

int main() {
    int data[] = {5, 2, 9, 1, 7, 6};
    int len = sizeof(data) / sizeof(data[0]);

    printf("Original array: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", data[i]);
    }

    shellSort(data, len);
    printf("\nSorted array: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}
