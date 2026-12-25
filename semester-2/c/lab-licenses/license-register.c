#include <stdio.h>
#include <string.h>

#define N 10

typedef struct Date {
    int month;
    int year;
} date_;


typedef struct License {
    date_ mydate;
    char name[100];
    char surn[100];
    char category[10];
    char nummer_licence[10];
} Licence_;


int input_date(Licence_ licence[N]) {
    char ch = 'y';
    int i = 0;

    while (ch == 'y' && i < N) {
        printf("Введіть місяць: ");
        scanf("%d", &licence[i].mydate.month);

        printf("Введіть рік: ");
        scanf("%d", &licence[i].mydate.year);
        
        printf("Введіть ім'я: ");
        scanf("%99s", licence[i].name);

        printf("Введіть прізвище: ");
        scanf("%99s", licence[i].surn);

        printf("Введіть категорію: ");
        scanf("%9s", licence[i].category);

        printf("Введіть номер ліцензії: ");
        scanf("%9s", licence[i].nummer_licence);

        i++;

        if (i < N) {
            printf("Додати ще одну ліцензію? (y/n): ");
            scanf(" %c", &ch);
        }
    }
    return i;
}


void search(Licence_ licence[N], int count) {
    int search_year;
    int found = 0;

    
    printf("Введіть рік видачі для пошуку: ");
    scanf("%d", &search_year);

    printf("\nРезультати пошуку за %04d:\n", search_year);
    for (int i = 0; i < count; i++) {
        if (licence[i].mydate.year == search_year) {
            printf("Ліцензія #%s ", licence[i].nummer_licence);
            found++;
        }
    }

    if (found == 0)
    printf("Ліцензій за %d не знайдено.\n", search_year);
}



void output_date(Licence_ licence[N], int count) {
    for (int i = 0; i < count; i++) {
        printf("Ліцензія #%d:\n", i + 1);
        printf("  Дата: %02d.%04d\n", licence[i].mydate.month, licence[i].mydate.year);
        printf("  Ім'я: %s\n", licence[i].name);
        printf("  Прізвище: %s\n", licence[i].surn);
        printf("  Категорія: %s\n", licence[i].category);
        printf("  Номер ліцензії: %s\n\n", licence[i].nummer_licence);
    }
}





void menu(Licence_ licence[N]) {
    int count = 0;
    int choice;
     do {
        printf("1. Введення\n");
        printf("2. Пошук за роком\n");
        printf("3. Вивести всі наявні ліцензії\n");
        printf("0. Вихід\n");
        printf("Виберіть 0-3: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                count = input_date(licence);
                break;
            case 2:
                search(licence, count);
                break;
            case 3:
                output_date(licence, count);
                break;
            case 0:
                printf("Кінець роботи\n");
                break;
            
        }
    } while (choice != 0);
}
    
int main(void) {
    Licence_ licence[N];
    menu(licence);
    
}