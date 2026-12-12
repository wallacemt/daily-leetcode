#include <stdlib.h>
#include <math.h>

/**
 * Calcula o produto dos dois maiores valores absolutos.
 * Multiplica por 100.000 conforme a lógica original.
 */
long long maxProduct(int* nums, int numsSize) {
    if (numsSize < 2) return 0;

    long long max1 = 0;  
    long long max2 = 0;  

    for (int i = 0; i < numsSize; i++) { 
        long long val = (long long)nums[i];
        long long absVal = (val < 0) ? -val : val;

        if (absVal > max1) {
            max2 = max1;
            max1 = absVal;
        } else if (absVal > max2) {
            max2 = absVal;
        }
    }
 
    return max1 * max2 * 100000LL;
}