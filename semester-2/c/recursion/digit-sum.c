#include <stdio.h>
#include <stdlib.h>

int Sum (int n)
{ 
    if (n<10)
        return n;
    else 
    return (n%10)  + Sum (n/10);
}
int main(){
    int n;
    printf("Введіть число: ");
    scanf("%d" , &n);
    
    int result = Sum (n);
    printf("Сума цифр: %d\n ", result);
    
    return 0;
}