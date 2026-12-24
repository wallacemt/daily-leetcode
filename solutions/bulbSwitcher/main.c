#include <math.h>

/**
 * O número de lâmpadas acesas é igual à quantidade de quadrados perfeitos <= n.
 * Isso é equivalente a floor(sqrt(n)).
 */
int bulbSwitch(int n) {
    if (n <= 0) return 0;
    return (int)sqrt(n);
}