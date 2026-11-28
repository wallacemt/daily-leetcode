#include <stdlib.h>
#include <limits.h>

typedef struct {
    int factor;
    int price;
} Item;

static int compareItems(const void* a, const void* b) {
    const Item* x = (const Item*)a;
    const Item* y = (const Item*)b;

    return (x->price > y->price) - (x->price < y->price);
}

int maximumSaleItems(
    int** items,
    int itemsSize,
    int* itemsColSize,
    int budget
) {
    (void)itemsColSize;

    int maxFactor = 0;
    int minPrice = INT_MAX;

    int* freq = calloc(itemsSize + 1, sizeof(int));
    int* gain = calloc(itemsSize + 1, sizeof(int));
    Item* sortedItems = malloc(itemsSize * sizeof(Item));

    if (freq == NULL || gain == NULL || sortedItems == NULL) {
        free(freq);
        free(gain);
        free(sortedItems);
        return 0;
    }

    for (int i = 0; i < itemsSize; i++) {
        int factor = items[i][0];
        int price = items[i][1];

        freq[factor]++;

        if (factor > maxFactor) {
            maxFactor = factor;
        }

        if (price < minPrice) {
            minPrice = price;
        }

        sortedItems[i].factor = factor;
        sortedItems[i].price = price;
    }

    for (int factor = 1; factor <= maxFactor; factor++) {
        if (freq[factor] == 0) {
            continue;
        }

        int count = 0;

        for (int multiple = factor; multiple <= maxFactor;
             multiple += factor) {
            count += freq[multiple];
        }

        gain[factor] = count - 1;
    }

    qsort(
        sortedItems,
        itemsSize,
        sizeof(Item),
        compareItems
    );

    long long answer = 0;

    for (int i = 0; i < itemsSize; i++) {
        int factor = sortedItems[i].factor;
        int price = sortedItems[i].price;

        if ((long long)price > 2LL * minPrice) {
            break;
        }

        int take = gain[factor];
        int affordable = budget / price;

        if (take > affordable) {
            take = affordable;
        }

        answer += 2LL * take;
        budget -= take * price;
    }

    answer += budget / minPrice;

    free(freq);
    free(gain);
    free(sortedItems);

    return (int)answer;
}