#include <stdio.h>


void printShortestWord(const char *str)
{
    int i = 0;          
    int n = 0;           
    int min_n = 9999;    
    int tmp = 0;         
    int minStart = 0;   

    while (str[i] != '\0')         
    {
        
        while (str[i] == ' ' && str[i] != '\0')
        {
            i++;
        }

        
        if (str[i] == '\0')
        {
            break;
        }

        
        tmp = i;
        n = 0;   

       
        while (str[i] != ' ' && str[i] != '\0')
        {
            i++;
            n++;
        }

        
        if (n < min_n)
        {
            min_n = n;
            minStart = tmp;
        }
        
        
    }

    
    if (min_n == 9999)
    {
        printf("В строке нет слов.\n");
    }
    else
    {
        
        printf("Самое короткое слово: ");
        for (int j = 0; j < min_n; j++)
        {
            printf("%c", str[minStart + j]);
        }
        printf("\n");
    }
}

int main(void)
{
    char str[] = "The weather is good";
    
    printShortestWord(str);

    return 0;
}