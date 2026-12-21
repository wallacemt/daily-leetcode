#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#define OFFSET 1000
#define MAX_LEN 41
#define DIFF_SIZE 2001

// Estrutura para evitar globais estáticas (Thread-safety)
typedef struct {
    bool memo[MAX_LEN][MAX_LEN][DIFF_SIZE];
    int n1, n2;
} Solver;

static bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

static bool solve(const char* s1, const char* s2, int i, int j, int diff, Solver* S) {
    if (i == S->n1 && j == S->n2) {
        return diff == 0;
    }

    if (S->memo[i][j][diff + OFFSET]) {
        return false;
    }
    S->memo[i][j][diff + OFFSET] = true;

    // Caso 1: Expandir números em s1 (aumenta diff)
    if (i < S->n1 && isDigit(s1[i])) {
        int val = 0;
        for (int k = i; k < S->n1 && isDigit(s1[k]) && k < i + 3; k++) {
            val = val * 10 + (s1[k] - '0');
            if (solve(s1, s2, k + 1, j, diff + val, S)) return true;
        }
        return false; // Deve processar todos os dígitos como um bloco numérico
    }

    // Caso 2: Expandir números em s2 (diminui diff)
    if (j < S->n2 && isDigit(s2[j])) {
        int val = 0;
        for (int k = j; k < S->n2 && isDigit(s2[k]) && k < j + 3; k++) {
            val = val * 10 + (s2[k] - '0');
            if (solve(s1, s2, i, k + 1, diff - val, S)) return true;
        }
        return false;
    }

    // Caso 3: s1 tem crédito de caracteres (diff > 0), consome um char de s2
    if (diff > 0) {
        if (j < S->n2 && !isDigit(s2[j])) {
            return solve(s1, s2, i, j + 1, diff - 1, S);
        }
        return false;
    }
    
    // Caso 4: s2 tem crédito de caracteres (diff < 0), consome um char de s1
    if (diff < 0) {
        if (i < S->n1 && !isDigit(s1[i])) {
            return solve(s1, s2, i + 1, j, diff + 1, S);
        }
        return false;
    }

    // Caso 5: Ambos em caracteres literais, devem ser iguais
    if (i < S->n1 && j < S->n2 && s1[i] == s2[j]) {
        return solve(s1, s2, i + 1, j + 1, 0, S);
    }

    return false;
}

bool possiblyEquals(char* s1, char* s2) {
    Solver* S = (Solver*)calloc(1, sizeof(Solver));
    if (!S) return false;
    
    S->n1 = strlen(s1);
    S->n2 = strlen(s2);
    
    bool result = solve(s1, s2, 0, 0, 0, S);
    free(S);
    return result;
}