#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"

static const char *DATA_FILE = "products.bin";


void load_binary(Product_List **catalog, int *itemCount) {
    FILE *f = fopen(DATA_FILE, "rb");
    if (!f) return;
    fread(itemCount, sizeof(int), 1, f);
    *catalog = malloc(sizeof(Product_List) * (*itemCount));
    for (int i = 0; i < *itemCount; i++) {
        int len;
        fread(&(*catalog)[i].Prod_Drink_, sizeof(Prod_Drink), 1, f);
        fread(&len, sizeof(int), 1, f);
        (*catalog)[i].Common_.name = malloc(len);
        fread((*catalog)[i].Common_.name, 1, len, f);
        fread(&(*catalog)[i].Common_.price, sizeof(float), 1, f);

        if ((*catalog)[i].Prod_Drink_ == PRODUCT) {
            fread(&len, sizeof(int), 1, f);
            (*catalog)[i].Choice_.Products_.month = malloc(len);
            fread((*catalog)[i].Choice_.Products_.month, 1, len, f);
            fread(&(*catalog)[i].Choice_.Products_.quantity, sizeof(int), 1, f);
        }
        else {
            fread(&(*catalog)[i].Choice_.Drink_.carbonation, sizeof(int),   1, f);
            fread(&(*catalog)[i].Choice_.Drink_.alcohol,sizeof(float), 1, f);
        }
    }
    fclose(f);
}


void save_binary(const Product_List *catalog, int itemCount) {
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f) return;
    fwrite(&itemCount, sizeof(int), 1, f);
    for (int i = 0; i < itemCount; i++) {
        int len;
        fwrite(&catalog[i].Prod_Drink_, sizeof(Prod_Drink), 1, f);
        len = strlen(catalog[i].Common_.name) + 1;
        fwrite(&len, sizeof(int), 1, f);
        fwrite(catalog[i].Common_.name, 1, len, f);
        fwrite(&catalog[i].Common_.price, sizeof(float), 1, f);

        if (catalog[i].Prod_Drink_ == PRODUCT) {
            len = strlen(catalog[i].Choice_.Products_.month) + 1;
            fwrite(&len, sizeof(int), 1, f);
            fwrite(catalog[i].Choice_.Products_.month, 1, len, f);
            fwrite(&catalog[i].Choice_.Products_.quantity, sizeof(int), 1, f);
        }
        else {
            fwrite(&catalog[i].Choice_.Drink_.carbonation, sizeof(int), 1, f);
            fwrite(&catalog[i].Choice_.Drink_.alcohol,      sizeof(float), 1, f);
        }
    }
    fclose(f);
}


void add_products(Product_List **catalog, int *itemCount) {
    int choice;
    do {
        printf("\n(1) Додати продукт\n"
                    "(2) Додати напій\n"
                    "(0) Скасувати: ");
        scanf("%d", &choice);
    } while (choice < 0 || choice > 2);

    if (choice == 0) return;

    char buffer[256];
    printf("Введіть назву: ");
    scanf(" %255[^\n]", buffer);

    float price;
    do {
        printf("Введіть ціну: ");
        scanf("%f", &price);
        if (price < 0) printf("Ціна не може бути від’ємною.\n");
    } while (price < 0);

    int index = *itemCount;
    *catalog = realloc(*catalog, sizeof(Product_List) * (index + 1));

    (*catalog)[index].Common_.name = malloc(strlen(buffer) + 1);
    strcpy((*catalog)[index].Common_.name, buffer);
    (*catalog)[index].Common_.price = price;
    (*catalog)[index].Prod_Drink_ = (choice == 1 ? PRODUCT : DRINK);

    if (choice == 1) {
        printf("Введіть місяць придатності: ");
        scanf(" %255s", buffer);
        (*catalog)[index].Choice_.Products_.month = malloc(strlen(buffer) + 1);
        strcpy((*catalog)[index].Choice_.Products_.month, buffer);

        int inStock;
        do {
            printf("Введіть кількість: ");
            scanf("%d", &inStock);
            if (inStock < 0) printf("Кількість не може бути від’ємною.\n");
        } while (inStock < 0);
        (*catalog)[index].Choice_.Products_.quantity = inStock;

    } else {
        int isGas;
        do {
            printf("(1) Газований   (0) Негазований: ");
            scanf("%d", &isGas);
        } while (isGas != 0 && isGas != 1);
        (*catalog)[index].Choice_.Drink_.carbonation = isGas;

        float alcohol;
        do {
            printf("Вміст алкоголю %% (0–100): ");
            scanf("%f", &alcohol);
        } while (alcohol < 0 || alcohol > 100);
        (*catalog)[index].Choice_.Drink_.alcohol = alcohol;
    }

    (*itemCount)++;
    save_binary(*catalog, *itemCount);
    printf("Товар додано.\n");
}


int remove_products(Product_List **catalog, int *itemCount, const char *name) {
    for (int i = 0; i < *itemCount; i++) {
        if (strcmp((*catalog)[i].Common_.name, name) == 0) {
            free((*catalog)[i].Common_.name);
            if ((*catalog)[i].Prod_Drink_ == PRODUCT)
                free((*catalog)[i].Choice_.Products_.month);
            for (int j = i; j < *itemCount - 1; j++)
                (*catalog)[j] = (*catalog)[j + 1];
            (*itemCount)--;
            *catalog = realloc(*catalog, sizeof(Product_List) * (*itemCount));
            return 1;
        }
    }
    return 0;
}


void display_all_products(const Product_List *catalog, int itemCount) {
    printf("\n(1) Весь список товарів:\n");
    for (int i = 0; i < itemCount; i++) {
        if (catalog[i].Prod_Drink_ == PRODUCT) {
            printf("  [%d] %s | %.2f ₴ | Вжити до %s | К-сть = %d\n",
                   i,
                   catalog[i].Common_.name,
                   catalog[i].Common_.price,
                   catalog[i].Choice_.Products_.month,
                   catalog[i].Choice_.Products_.quantity);
        } else {
            printf("  [%d] %s | %.2f ₴ | Напій %s | Вміст алко = %.1f%%\n",
                   i,
                   catalog[i].Common_.name,
                   catalog[i].Common_.price,
                   catalog[i].Choice_.Drink_.carbonation ? "газований" : "негазований",
                   catalog[i].Choice_.Drink_.alcohol);
        }
    }
}


void search_products(const Product_List *catalog, int itemCount) {
    if (itemCount == 0) {
        printf("Немає записів.\n");
        return;
    }

    int choice1, found = 0;
    do {
        printf("\nПошук:\n");
        printf("(1) За діапазоном цін\n");
        printf("(2) За діапазоном кількості (продукти)\n");
        printf("(3) За газ/негаз (напої)\n");
        printf("(4) За діапазоном %% алкоголю (напої)\n");
        printf("(5) Показати всі\n");
        printf("(0) Назад\n");
        printf("Ваш вибір: ");
        scanf("%d", &choice1);
    } while (choice1 < 0 || choice1 > 5);

    if (choice1 == 0) return;

    if (choice1 == 1) {
        float lo, hi;
        printf("Від ціни: "); scanf("%f", &lo);
        printf("До ціни: "); scanf("%f", &hi);
        for (int i = 0; i < itemCount; i++) {
            float p = catalog[i].Common_.price;
            if (p >= lo && p <= hi) {
                printf("  %s | %.2f\n", catalog[i].Common_.name, p);
                found = 1;
            }
        }
    }
    else if (choice1 == 2) {
        int x, y;
        printf("Мінімальна к-сть: "); scanf("%d", &x);
        printf("Максимальна к-сть: "); scanf("%d", &y);
        for (int i = 0; i < itemCount; i++) {
            if (catalog[i].Prod_Drink_ == PRODUCT) {
                int quantity = catalog[i].Choice_.Products_.quantity;
                if (quantity  >= x && quantity  <= y) {
                    printf("  %s | к-сть=%d\n", catalog[i].Common_.name, quantity );
                    found = 1;
                }
            }
        }
    }
    else if (choice1 == 3) {
        int wantGas;
        printf("(1) Газований або (0) Негазований: ");
        scanf("%d", &wantGas);
        for (int i = 0; i < itemCount; i++) {
            if (catalog[i].Prod_Drink_ == DRINK && catalog[i].Choice_.Drink_.carbonation == wantGas) {
                printf("  %s | %s\n",
                       catalog[i].Common_.name,
                       wantGas ? "Газований" : "Негазований");
                found = 1;
            }
        }
    }
    else if (choice1 == 4) {
        float x, y;
        printf("Від %%: "); scanf("%f", &x);
        printf("До %%: "); scanf("%f", &y);
        for (int i = 0; i < itemCount; i++) {
            if (catalog[i].Prod_Drink_ == DRINK) {
                float alcohol = catalog[i].Choice_.Drink_.alcohol;
                if (alcohol >= x && alcohol <= y) {
                    printf("  %s | %.1f%%\n", catalog[i].Common_.name, alcohol);
                    found = 1;
                }
            }
        }
    }
    else {
        display_all_products(catalog, itemCount);
        return;
    }

    if (!found) {
        printf("Нічого не знайдено.\n");
    }
}


void main_menu(Product_List **catalog, int *itemCount) {
    int role;
    while (1) {
        printf("\nГоловне меню:\n");
        printf("(1) Адмін\n");
        printf("(2) Клієнт\n");
        printf("(0) Вихід\n");
        printf("Ваш вибір: ");
        if (scanf("%d", &role) != 1) break;

        if (role == 1) {
            int choice2;
            while (1) {
                printf("\nМеню Адміна:\n");
                printf("(1) Додати товар\n");
                printf("(2) Видалити товар\n");
                printf("(3) Пошук товарів\n");
                printf("(4) Показати всі наявні товари\n");
                printf("(9) Вивід тільки напоїв");
                printf("(0) Повернутися назад\n");
                printf("\nВаш вибір: ");
                scanf("%d", &choice2);



                if (choice2 == 0) break;
                switch (choice2) {
                    case 1: add_products(catalog, itemCount); break;
                    case 2: {
                        char nameBuf[256];
                        printf("Введіть назву для видалення: ");
                        scanf(" %255s", nameBuf);
                        if (remove_products(catalog, itemCount, nameBuf)) {
                            save_binary(*catalog, *itemCount);
                            printf("Видалено.\n");
                        } else {
                            printf("Не знайдено.\n");
                        }
                        break;
                    }
                    case 3: search_products(*catalog, *itemCount); break;
                    case 4: display_all_products(*catalog, *itemCount); break;
                    case 9: display_drinks_products(*catalog, *itemCount); break;
                    default: printf("Невірний вибір.\n");
                }
            }
        }
        else if (role == 2) {
            int choice3;
            while (1) {
                printf("\nМеню Клієнта:\n");
                printf("(1) Пошук товарів\n");
                printf("(2) Показати всі наявні товари\n");
                printf("(0) Повернутися назад\n");
                printf("Ваш вибір: ");
                scanf("%d", &choice3);

                if (choice3 == 0) break;
                if (choice3 == 1) search_products(*catalog, *itemCount);
                else if (choice3 == 2) display_all_products(*catalog, *itemCount);
                else printf("Невірний вибір.\n");
            }
        }
        else if (role == 0) {
            break;
        }
        else {
            printf("Невірний вибір.\n");
        }
    }
}


void free_catalog(Product_List *catalog, int itemCount) {
    for (int i = 0; i < itemCount; i++) {
        free(catalog[i].Common_.name);
        if (catalog[i].Prod_Drink_ == PRODUCT)
            free(catalog[i].Choice_.Products_.month);
    }
    free(catalog);
}

void display_drinks_products(const Product_List *catalog, int itemCount) {
    printf("Весь список напоїв:\n");
    for (int i = 0; i < itemCount; i++) {
        if (catalog[i].Prod_Drink_ == DRINK) {
            printf(" [%d] %s | %.2f ₴ | Напій %s | Вміст алко = %.1f%%\n",
                   i,
                   catalog[i].Common_.name,
                   catalog[i].Common_.price,
                   catalog[i].Choice_.Drink_.carbonation ? "газований" : "негазований",
                   catalog[i].Choice_.Drink_.alcohol);
        }

    }
}
