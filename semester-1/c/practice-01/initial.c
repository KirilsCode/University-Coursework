#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int x;
    puts("Enter x:");
    scanf("%d", &x);

    if (x < 0)
          if (x == -1)
                 puts("Error");
          else
              printf("%f\n", (double)1/x + 1);
    else if (x >= 3)
        printf("%f\n", sqrt(x));

         else
        printf("%d\n", x * x * x);

    return 0;
}

