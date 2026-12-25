#include <stdio.h>

void printShortestWord(const char *str)
{
    int i = 0; //індекс для проходу по рядку
    int minLen = 0; //довжина найкоротшого слова
    int minStart = 0; //індекс початку найкоротшого слова

    while (str[i] != '\0') 
    
    {
        while (str[i] == ' ') //пропуск пробілів
            i++;

        int start = i; //початок поточного слова
        int len = 0; //довжина поточного слова

        while (str[i] != ' ' && str[i] != '\0')
        {
            i++;
            len++;
        }
//якщо слово є , і воно є найкоротшим - зберігаємо
        if (len > 0)
        {
            if (minLen == 0 || len < minLen)
            {
                minLen = len;
                minStart = start;
            }
        }
    }

    if (minLen == 0)
    {
        printf("В строке нет слов.\n");
        return;
    }

    printf("Самое короткое слово: ");
    for (int j = 0; j < minLen; j++)
        printf("%c", str[minStart + j]);
    printf("\n");
}

int main(void)
{
    char str[256];

    printf("Введите строку: ");

    int i = 0;
    char c;
    while ((c = getchar()) != '\n' && i < 255)
        str[i++] = c;
    str[i] = '\0';

    printShortestWord(str);

    return 0;
}