#include <stdio.h>

void swap(int*data, int i, int j){
    int temp = data[i];
    data[i] = data[j];
    data[j] = temp;
}

//n是当前堆的大小，index是当前需要调整的节点
void adjustHeap(int* data, int n, int index){
    while (1)
    {
        int lchild = 2*index + 1;
        int rchild = 2*index + 2;
        int largest = index;

        if(lchild < n && data[lchild] > data[largest]){
            largest = lchild;
        }
        if(rchild < n && data[rchild] > data[largest]){
            largest = rchild;
        }
        if(largest == index){
            break;
        }

        int temp = data[index];
        data[index] = data[largest];
        data[largest] = temp;
        index = largest;
    }

}

void buildHeap(int* data, int n){
    for(int i = n/2 - 1; i >= 0; i--){
        adjustHeap(data, n, i);
    }
}

int main(){
    int data[] = {5, 2, 9, 1, 7, 6};
    int len = sizeof(data) / sizeof(data[0]);

    printf("Original array: ");
    for(int i = 0; i < len; i++){
        printf("%d ", data[i]);
    }

    buildHeap(data, len);
    for(int i = len - 1; i > 0; i--){
        swap(data, 0, i);
        adjustHeap(data, i, 0);
    }

    printf("\nSorted array: ");
    for(int i = 0; i < len; i++){
        printf("%d ", data[i]);
    }
    printf("\n");
}
