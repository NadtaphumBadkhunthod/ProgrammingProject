#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int arr[], int n) {
    for (int i = 0; i <= n - 2; i++) {
        for (int j = 0; j <= n - i - 2; j++) {
            if (arr[j] > arr[j+1]) {
                swap(&arr[j],&arr[j+1]);
            }
        }
    }
}

void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d  ",arr[i]);
    }

    printf("\n");
    
}

int main() {
    int numbers[20];
    int count;
    
    printf("Number but not more than yeesib: ");
    scanf("%d",&count);

    if (count > 20) {
        return 0;
    }
    
    for (int i = 0; i < count; i++) {
        printf("Numer tour ti %d: ",i+1);
        scanf("%d",&numbers[i]);
    }
    
    
    printf("before sort: ");
    print_array(numbers,count);
    
    bubble_sort(numbers,count);
    
    printf("after sort: ");
    print_array(numbers,count);
    
    return 0;
}
