#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int num1, num2;
    
    printf("input num1: ");
    scanf("%d",&num1);
    printf("input num2: ");
    scanf("%d",&num2);
    
    printf("Before swap : num1 = %d, num2 = %d\n",num1,num2);
    
    swap(&num1,&num2);
    
    printf("After swap : num1 = %d, num2 = %d\n",num1,num2);
    
    return 0;
}
