#include <stdio.h>

void insertSort(int *data, int len) {
    for (int i = 1; i < len; i++) {
        int key = data[i];
        int j = i - 1;

        // 将大于key的元素向后移动一位
        while (j >= 0 && data[j] > key) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = key; // 插入key到正确位置
    }
}

int main() {
    int data[] = {64, 34, 25, 12, 22, 11, 90};
    int len = sizeof(data) / sizeof(data[0]); // 计算数组长度

    printf("Original array: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    insertSort(data, len);

    printf("Sorted array: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}
