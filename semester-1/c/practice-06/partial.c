#include <stdio.h>
int count_numb(int num){

    int count = 0;
    while (num != 0){
        num/=10;
        count++;
    }
    return count;

}

int sum_numb(int num){

    int sum = 0;
    while (num > 0){
        sum+=num%10;
        num/=10;

    }
    return sum;
}


int main()
{
    int num;
    int count;
    int sum;


    printf("Введіть число");
    scanf("%d", &num);

    count=count_numb(num);
    printf("Кількість цифр: %d\n" , count );

    sum=sum_numb(num);
    printf( "Сума цифр: %d\n" , sum);



    return 0;
}

