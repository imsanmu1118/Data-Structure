#include <stdio.h>

void binaryInsertSort(int* data, int len){
    int low , high , mid;
    int key;
    for(int i = 1 ; i < len ; i++){
        key = data[i];
        low = 0;
        high = i - 1;
        while(low <= high){
            mid = (low + high) / 2;
            if(data[mid] > key){
                high = mid - 1;
            }
            else{
                low = mid + 1;
            }
        }
        for(int j = i - 1;j >= low;j--){
            data[j + 1] = data[j];
        }
        data[low] = key;
    }
}

int main(){
    int data[] = {5, 2, 9, 1, 5, 6};
    int len = sizeof(data) / sizeof(data[0]);

    printf("Original array: ");
    for(int i = 0; i < len; i++){
        printf("%d ", data[i]);
    }

    binaryInsertSort(data, len);
    printf("\nSorted array: ");
    for(int i = 0; i < len; i++){
        printf("%d ", data[i]);
    }
}
