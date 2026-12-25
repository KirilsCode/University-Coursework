#include <stddef.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "data.h"

int main(void) {
    
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Product_List *catalog = NULL;
    int itemCount = 0;

    load_binary(&catalog, &itemCount);
    main_menu(&catalog, &itemCount);
    free_catalog(catalog, itemCount);

    return 0;
}

