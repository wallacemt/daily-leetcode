#include <stdlib.h>
#include <limits.h>

/**
 * Calcula o índice com a mínima diferença média absoluta.
 * Complexidade de Tempo: O(n)
 * Complexidade de Espaço: O(1)
 */
int minimumAverageDifference(int* nums, int numsSize) {
    if (numsSize == 0) return -1;

    long long total_sum = 0;
    for (int i = 0; i < numsSize; i++) {
        total_sum += nums[i];
    }

    long long prefix_sum = 0;
    long long min_diff = LLONG_MAX;
    int result_idx = -1;

    for (int i = 0; i < numsSize; i++) {
        prefix_sum += nums[i];
        
        long long left_avg = prefix_sum / (i + 1);
        
        long long right_avg = 0;
        if (i < numsSize - 1) {
            right_avg = (total_sum - prefix_sum) / (numsSize - i - 1);
        }
        
        long long current_diff = left_avg - right_avg;
        if (current_diff < 0) current_diff = -current_diff; // Equivalente a llabs

        if (current_diff < min_diff) {
            min_diff = current_diff;
            result_idx = i;
        }
        if (min_diff == 0) {
            return result_idx;
        }
    }

    return result_idx;
}