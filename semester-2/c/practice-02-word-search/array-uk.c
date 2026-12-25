#include <stdio.h>
#include <string.h>
 
//функція для видалення зайвих пробілів із рядка
void removeExtraSpaces(char *str) {
    int i = 0, j = 0;
    //пропускаємо початкові пробіли
    while (str[i] == ' ') {
        i++;
    }
    //Копіюємо символи, пропускаючи пропуски, що повторюються
    for (; str[i] != '\0'; i++) {
        if (str[i] == ' ' && str[i - 1] == ' ')
            continue;
        str[j++] = str[i];
    }
    //видаляємо пробіл у кінці, якщо він є
    if (j > 0 && str[j - 1] == ' ')
        j--;
    str[j] = '\0';
}
 
//функція для введення рядка з клавіатури
void inputString(const char *prompt, char *str, int size) {
    printf("%s", prompt);
    fgets(str, size, stdin);
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';
}
 
//функція для пошуку заданого слова в реченні та виведення його позицій
void searchWordPositions(const char *sentence, const char *searchWord) {
    char sentenceCopy[256];
    strcpy(sentenceCopy, sentence); //робимо копію, оскільки strtok змінює рядок
 
    // Визначаємо роздільники (пробіл, кома, крапка, знак оклику, знак питання, крапка з комою, двокрапка)
    const char delimiters[] = " ,.!?;:";
    char *token = strtok(sentenceCopy, delimiters);
    int pos = 1;
 
    while (token != NULL) {
        if (strcmp(token, searchWord) == 0) {
            printf("Знайдено збіг: '%s' на позиції %d\n", token, pos);
        }
        pos++;
        token = strtok(NULL, delimiters);
    }
}
 
int main() {
    char sentence[256];
    char searchWord[50];
 
    inputString("Введіть речення: ", sentence, sizeof(sentence));
    inputString("Введіть слово для пошуку: ", searchWord, sizeof(searchWord));
 
 
    removeExtraSpaces(sentence);
    printf("Відформатоване речення: '%s'\n", sentence);
 
    searchWordPositions(sentence, searchWord);
 
    return 0;
}
 
 