#include <stdlib.h>
#include <string.h>

/**
 * Verifica se dois caracteres são consecutivos no alfabeto (circular).
 * Ex: 'a'-'b' são, 'z'-'a' são.
 */
static int are_consecutive(char a, char b) {
    int diff = a - b;
    if (diff < 0) diff = -diff;
    // 1: adjacentes (ex: b,c)
    // 25: extremidades do alfabeto (a,z)
    return (diff == 1 || diff == 25);
}

/**
 * Remove pares consecutivos de forma iterativa usando uma pilha.
 * Retorna uma nova string alocada que deve ser liberada pelo chamador.
 */
char* resultingString(const char* s) {
    if (!s) return NULL;
    
    int n = (int)strlen(s);
    char* stack = (char*)malloc((size_t)n + 1);
    if (!stack) return NULL;

    int top = 0;
    for (int i = 0; i < n; i++) {
        char current = s[i];
        
        // Se a pilha não estiver vazia e o topo for consecutivo ao atual
        if (top > 0 && are_consecutive(stack[top - 1], current)) {
            top--; // "Aniquila" o caractere anterior
        } else {
            stack[top++] = current; // Adiciona à pilha
        }
    }

    stack[top] = '\0';
    
    // Opcional: realloc para economizar memória se muitos caracteres foram removidos
    char* optimized_ptr = realloc(stack, (size_t)top + 1);
    return optimized_ptr ? optimized_ptr : stack;
}