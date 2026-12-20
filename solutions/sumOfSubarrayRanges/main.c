#include <stdlib.h>

/**
 * Calcula a soma das amplitudes de todos os subarrays.
 * Complexidade: O(N) tempo, O(N) espaço.
 */
long long subArrayRanges(int* nums, int numsSize) {
    if (numsSize == 0) return 0;
    
    int n = numsSize;
    long long ans = 0;
    int* stack = (int*)malloc((n + 1) * sizeof(int));
    if (!stack) return 0;

    // 1. Calcular a soma de todos os MÁXIMOS de subarrays
    int top = -1;
    for (int i = 0; i <= n; i++) {
        while (top >= 0 && (i == n || nums[stack[top]] < nums[i])) {
            int j = stack[top--];
            long long left = j - (top >= 0 ? stack[top] : -1);
            long long right = i - j;
            ans += (long long)nums[j] * left * right;
        }
        stack[++top] = i;
    }

    // 2. Calcular a soma de todos os MÍNIMOS de subarrays
    top = -1;
    for (int i = 0; i <= n; i++) {
        while (top >= 0 && (i == n || nums[stack[top]] > nums[i])) {
            int j = stack[top--];
            long long left = j - (top >= 0 ? stack[top] : -1);
            long long right = i - j;
            ans -= (long long)nums[j] * left * right;
        }
        stack[++top] = i;
    }

    free(stack);
    return ans;
}