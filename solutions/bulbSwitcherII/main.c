#include <stdio.h>

/**
 * Resolve o problema Bulb Switcher II.
 * O estado das lâmpadas tem um período de 6.
 */
int flipLights(int n, int presses) {
    // Se n > 6, o comportamento é idêntico a n = 6 devido à periodicidade.
    if (n > 6) n = 6;
    
    int states[16]; // No máximo 16 estados (2^4 botões)
    int count = 0;

    for (int mask = 0; mask < 16; mask++) {
        // Contagem de bits setados (popcount)
        int minPresses = 0;
        for (int b = 0; b < 4; b++) {
            if ((mask >> b) & 1) minPresses++;
        } 
        if (minPresses <= presses && (presses - minPresses) % 2 == 0) {
            int state = 0;
            for (int i = 0; i < n; i++) {
                int lightOn = 1; // Começa acesa
                int bulbIdx = i + 1;

                if (mask & 1) lightOn ^= 1;            // Botão 1: Todas
                if ((mask & 2) && bulbIdx % 2 == 0)    // Botão 2: Pares
                    lightOn ^= 1;
                if ((mask & 4) && bulbIdx % 2 == 1)    // Botão 3: Ímpares
                    lightOn ^= 1;
                if ((mask & 8) && bulbIdx % 3 == 1)    // Botão 4: 3k + 1
                    lightOn ^= 1;

                if (lightOn) state |= (1 << i);
            }
 
            int found = 0;
            for (int j = 0; j < count; j++) {
                if (states[j] == state) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                states[count++] = state;
            }
        }
    }

    return count;
}