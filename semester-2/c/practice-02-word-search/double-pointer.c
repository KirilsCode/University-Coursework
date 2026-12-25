#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//функція для видалення зайвих пробілів із рядка
void removeExtraSpaces(char **pstr) {
    char *s = *pstr;
    int i = 0, j = 0;
    size_t len = strlen(s);

    // пропускаємо початкові пробіли
    while (s[i] == ' ') i++;

    //виділяємо буфер під результат
    char *result = malloc(len + 1);
    if (!result) {
        fprintf(stderr, "Помилка виділення пам'яті\n");
        exit(EXIT_FAILURE);
    }

    // копіюємо, пропускаючи пробіли, що повторюються
    for (; s[i] != '\0'; i++) {
        if (s[i] == ' ' && j > 0 && result[j-1] == ' ')
            continue;
        result[j++] = s[i];
    }
    // прибираємо пробіл у кінці, якщо він залишився
    if (j > 0 && result[j-1] == ' ')
        j--;
    result[j] = '\0';

    //Звільняємо старий рядок
    free(*pstr);

    //повертаємо новий рядок тому, хто викликає
    *pstr = result;
}

// функция для ввода строки с клавиатуры
void inputString(const char *prompt, char **pstr, int size) {
    printf("%s", prompt);

    //при першому виклику: виділяємо пам'ять під рядок
    if (*pstr == NULL) {
        *pstr = malloc(size);
        if (!*pstr) {
            fprintf(stderr, "Помилка виділення пам'яті\n");
            exit(EXIT_FAILURE);
        }
    }

    fgets(*pstr, size, stdin);
    size_t len = strlen(*pstr);
    if (len > 0 && (*pstr)[len-1] == '\n')
        (*pstr)[len-1] = '\0';
}

// функція для пошуку слова в реченні та виведення його позицій
void searchWordPositions(const char *sentence, const char *searchWord) {
    char buffer[256];
    strcpy(buffer, sentence); // strtok меняет строку

    const char delimiters[] = " ,.!?;:";
    char *token = strtok(buffer, delimiters);
    int pos = 1;

    while (token) {
        if (strcmp(token, searchWord) == 0) {
            printf("Знайдено збіг: '%s' на позиції %d\n", token, pos);
        }
        pos++;
        token = strtok(NULL, delimiters);
    }
}

int main() {
    char *sentence = NULL;
    char *searchWord = NULL;

    inputString("Введіть речення: ", &sentence, 256);
    inputString("Введіть слово для пошуку: ", &searchWord, 50);

    removeExtraSpaces(&sentence);
    printf("Відформатоване речення: '%s'\n", sentence);

    searchWordPositions(sentence, searchWord);

    //очищення пам'яті перед виходом 
    free(sentence);
    free(searchWord);

    return 0;
}
