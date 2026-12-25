#define DATA_H

typedef enum Prod_Drink {
    PRODUCT, // 0 - продукт
    DRINK //1 - напій
} Prod_Drink;

typedef struct P {
    char *month;    // до якого місяця строк годности
    int   quantity; // кількість в наявності
} Products;

typedef struct D {
    int   carbonation;  // 1 — газований, 0 — негазований
    float alcohol;      // вміст алкоголю (%)
} Drink;

typedef union Choice {
    Products Products_;
    Drink    Drink_;
} Choice;

typedef struct Common {
    float price;
    char  *name;
} Common;

typedef struct Shop {
    Common     Common_;
    Choice     Choice_;
    Prod_Drink Prod_Drink_;
} Product_List;


void load_binary(Product_List **catalog, int *itemCount);
void save_binary(const Product_List *catalog, int itemCount);
void add_products(Product_List **catalog, int *itemCount);
int remove_products(Product_List **catalog, int *itemCount, const char *name);
void display_all_products(const Product_List *catalog, int itemCount);
void search_products(const Product_List *catalog, int itemCount);

void display_drinks_products(const Product_List *catalog, int itemCount);

void free_catalog(Product_List *catalog, int itemCount);
void main_menu(Product_List **catalog, int *itemCount);

