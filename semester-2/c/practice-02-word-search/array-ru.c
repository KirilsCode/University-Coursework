#include <stdio.h>
#include <string.h>

// Функция для удаления лишних пробелов из строки
void removeExtraSpaces(char *str) {
    int i = 0, j = 0;
    // Пропускаем начальные пробелы
    while (str[i] == ' ') {
        i++;
    }
    // Копируем символы, пропуская повторяющиеся пробелы
    for (; str[i] != '\0'; i++) {
        if (str[i] == ' ' && str[i - 1] == ' ')
            continue;
        str[j++] = str[i];
    }
    // Удаляем пробел в конце, если он есть
    if (j > 0 && str[j - 1] == ' ')
        j--;
    str[j] = '\0';
}

// Функция для ввода строки с клавиатуры
void inputString(const char *prompt, char *str, int size) {
    printf("%s", prompt);
    fgets(str, size, stdin);
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';
}

// Функция для поиска заданного слова в предложении и вывода его позиций
void searchWordPositions(const char *sentence, const char *searchWord) {
    char sentenceCopy[256];
    strcpy(sentenceCopy, sentence); // делаем копию, так как strtok изменяет строку

    // Определяем разделители (пробел, запятая, точка, восклицательный знак, вопросительный знак, точка с запятой, двоеточие)
    const char delimiters[] = " ,.!?;:";
    char *token = strtok(sentenceCopy, delimiters);
    int pos = 0;

    while (token != NULL) {
        if (strcmp(token, searchWord) == 0) {
            printf("Найдено совпадение: '%s' на позиции %d\n", token, pos);
        }
        pos++;
        token = strtok(NULL, delimiters);
    }
}

int main() {
    char sentence[256];
    char searchWord[50];

    // Ввод предложения и слова для поиска
    inputString("Введите предложение: ", sentence, sizeof(sentence));
    inputString("Введите слово для поиска: ", searchWord, sizeof(searchWord));

    // Удаляем лишние пробелы
    removeExtraSpaces(sentence);
    printf("Отформатированное предложение: '%s'\n", sentence);

    // Ищем заданное слово и выводим его позиции
    searchWordPositions(sentence, searchWord);

    return 0;
}

