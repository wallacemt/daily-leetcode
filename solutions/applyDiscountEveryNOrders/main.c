#include <stdlib.h>

#define MAX_PRODUCT_ID 100001 // Ajuste conforme o limite do problema

typedef struct {
    int n;
    int discount;
    int count;
    int* priceMap; // Usamos um ponteiro para suportar IDs maiores com segurança
} Cashier;

Cashier* cashierCreate(int n, int discount, int* products, int productsSize, int* prices, int pricesSize) {
    Cashier* obj = (Cashier*)malloc(sizeof(Cashier));
    if (!obj) return NULL;

    obj->n = n;
    obj->discount = discount;
    obj->count = 0;
    
    // Alocamos o mapa de preços. Se os IDs forem esparsos e gigantes (>10^6), 
    // uma Hash Table seria necessária. Para IDs até 10^5, um array é mais rápido.
    obj->priceMap = (int*)calloc(MAX_PRODUCT_ID, sizeof(int));
    
    for (int i = 0; i < productsSize; i++) {
        obj->priceMap[products[i]] = prices[i];
    }

    return obj;
}

double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount, int amountSize) {
    if (!obj) return 0.0;
    
    obj->count++;
    double billTotal = 0;

    for (int i = 0; i < productSize; i++) {
        billTotal += (double)obj->priceMap[product[i]] * amount[i];
    }

    // Aplica o desconto a cada n-ésimo cliente
    if (obj->count % obj->n == 0) {
        billTotal -= (double)(obj->discount * billTotal) / 100.0;
    }

    return billTotal;
}

void cashierFree(Cashier* obj) {
    if (obj) {
        free(obj->priceMap);
        free(obj);
    }
}