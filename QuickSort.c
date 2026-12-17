#include <stdio.h>

int partition(int* data, int low , int high){
    int pivot = data[low];
    while(low < high){
        while(low < high && data[high] >= pivot){
            high--;
        }
        data[low] = data[high];
        while(low < high && data[low] <= pivot){
            low++;
        }
        data[high] = data[low];
    }
    data[low] = pivot;
    return low;
}

void quickSort(int* data, int low , int high){
    if(low < high){
        int pivotIndex = partition(data, low, high);
        quickSort(data, low, pivotIndex - 1);
        quickSort(data, pivotIndex + 1, high);
    }
}

int main(){
    int data[] = {5, 2, 9, 1, 7, 6};
    int len = sizeof(data) / sizeof(data[0]);

    printf("Original array: ");
    for(int i = 0; i < len; i++){
        printf("%d ", data[i]);
    }

    quickSort(data, 0, len - 1);
    printf("\nSorted array: ");
    for(int i = 0; i < len; i++){
        printf("%d ", data[i]);
    }
}
