#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// видаляє зайві пробіли
void removeExtraSpaces(char **pstr) {
    char *s = *pstr;
    int i = 0, j = 0;
    size_t len = strlen(s);
    while (s[i] == ' ') i++;                               // пропускаємо початкові пробіли

    char *result = malloc(len + 1);                        // виділяємо пам’ять під новий рядок
    if (!result) exit(EXIT_FAILURE);

    for (; s[i] != '\0'; i++) {
        if (s[i] == ' ' && j > 0 && result[j-1] == ' ')   // пропускаємо дубльовані пробіли
            continue;
        result[j++] = s[i];
    }
    if (j > 0 && result[j-1] == ' ') j--;                  // прибираємо пробіл у кінці
    result[j] = '\0';

    free(*pstr);                                           // звільняємо старий буфер
    *pstr = result;                                        // замінюємо на новий
}

// читає рядок, при першому виклику виділяє пам’ять
void inputString(const char *prompt, char **pstr, int size) {
    printf("%s", prompt);
    if (*pstr == NULL) {
        *pstr = malloc(size);                              // виділяємо пам’ять під рядок
        if (!*pstr) exit(EXIT_FAILURE);
    }
    fgets(*pstr, size, stdin);
    size_t len = strlen(*pstr);
    if (len > 0 && (*pstr)[len-1] == '\n')
        (*pstr)[len-1] = '\0';
}

int main() {
    char *sentence = NULL;
    char *searchWord = NULL;

    inputString("Введіть речення: ", &sentence, 256);
    inputString("Введіть слово для пошуку: ", &searchWord, 50);

    removeExtraSpaces(&sentence);
    printf("Відформатоване речення: '%s'\n", sentence);

    // створюємо масив вказівників на слова
    const char delimiters[] = " ,.!?;:";
    char *words[256];                                       // масив вказівників
    int wordCount = 0;

    char *token = strtok(sentence, delimiters);
    while (token != NULL) {
        if (wordCount < 256)
            words[wordCount++] = token;                     // зберігаємо вказівник на слово
        token = strtok(NULL, delimiters);
    }

    // шукаємо і виводимо позиції збігів
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i], searchWord) == 0)
            printf("Знайдено збіг: '%s' на позиції %d\n", words[i], i + 1);
    }

    free(sentence);
    free(searchWord);
    return 0;
}
