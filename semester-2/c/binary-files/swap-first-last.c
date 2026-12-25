// Бинарный файл. 
// Без записи в оперативную память поменять 1 и последнее число в бинарном файле

#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *file;
    int num, first_num, last_num, count, i;
    long first_pos, last_pos;
    
    
    file = fopen("numbers.bin", "wb");
    if (file == NULL) {
        printf("Ошибка при создании файла!\n");
        return 1;
    }
    
    printf("Введите количество чисел для записи: ");
    scanf("%d", &count);
    
    printf("Введите %d чисел для записи в файл:\n", count);
    for (i = 0; i < count; i++) {
        scanf("%d", &num);
        fwrite(&num, sizeof(int), 1, file);
    }
    
    fclose(file);
    
    
    file = fopen("numbers.bin", "r+b");
    if (file == NULL) {
        printf("Ошибка при открытии файла!\n");
        return 1;
    }
    
    
    first_pos = 0;
    last_pos = 0;
    
    // Читаем первое число
    fseek(file, first_pos, SEEK_SET);
    fread(&first_num, sizeof(int), 1, file);
    
    // Получаем позицию последнего числа
    fseek(file, last_pos, SEEK_END);
    last_pos = ftell(file) - sizeof(int);
    
    // Читаем последнее число
    fseek(file, last_pos, SEEK_SET);
    fread(&last_num, sizeof(int), 1, file);
    
    // Меняем местами первое и последнее число
    fseek(file, first_pos, SEEK_SET);
    fwrite(&last_num, sizeof(int), 1, file);
    
    fseek(file, last_pos, SEEK_SET);
    fwrite(&first_num, sizeof(int), 1, file);
    
    fclose(file);
    
    // Проверяем результат
    file = fopen("numbers.bin", "rb");
    if (file == NULL) {
        printf("Ошибка при открытии файла для проверки!\n");
        return 1;
    }
    
    printf("Содержимое файла после замены:\n");
    while (fread(&num, sizeof(int), 1, file) == 1) {
        printf("%d ", num);
    }
    printf("\n");
    
    fclose(file);
    
    return 0;
}