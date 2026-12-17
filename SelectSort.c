#include <stdio.h>

void swap(int *data, int i, int j) {
    int temp = data[i];
    data[i] = data[j];
    data[j] = temp;
}

void selectSort(int *data, int len) {
    for (int i = 0; i < len - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < len; j++) {
            if (data[j] < data[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(data, i, minIndex);
        }
    }
}

int main() {
    int data[] = {5, 2, 9, 1, 5, 6};
    int len = sizeof(data) / sizeof(data[0]);

    printf("Original array: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", data[i]);
    }

    selectSort(data, len);
    printf("\nSorted array: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", data[i]);
    }
}
