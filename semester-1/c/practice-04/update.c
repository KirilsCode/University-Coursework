#include <stdio.h>

int main() {
    int N, i;
    float x, a, result;

    printf("Vvedite znachenie N: ");
    scanf("%d", &N);


    for (x = 0.0; x <= 1.0; x = x + 0.1) {
        i = 1;
        a = x;
        result = a;


        while (i < N) {
            i++;
            a = a * (x / (i + 1));
            result = result + a;
        }


        printf("Rezultat summi dlya x = %.1f: %f\n", x, result);
    }

    return 0;
}

