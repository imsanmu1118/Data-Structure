#include <stdio.h>
#include <stdlib.h>

void merge(int* data, int left, int mid, int right) {
    int n1 = mid - left + 1;// Size of left subarray
    int n2 = right - mid;// Size of right subarray

    int* L = (int*)malloc(n1 * sizeof(int));
    int* R = (int*)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        L[i] = data[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = data[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            data[k] = L[i];
            i++;
        } else {
            data[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        data[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        data[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void mergeSort(int* data, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(data, left, mid);
        mergeSort(data, mid + 1, right);

        merge(data, left, mid, right);
    }
}

int main() {
    int data[] = {5, 2, 9, 1, 7, 6};
    int len = sizeof(data) / sizeof(data[0]);

    printf("Original array: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", data[i]);
    }

    mergeSort(data, 0, len - 1);
    printf("\nSorted array: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}
