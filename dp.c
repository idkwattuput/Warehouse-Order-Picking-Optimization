#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define MAX_N 24
#define INF INT_MAX

static int n;
static int dist[MAX_N + 1][MAX_N + 1];
static int *memo;

/* Top-down TSP: mask stores the remaining items. */
static int tsp(int current, unsigned mask) {
    // Base case: return to depot after collecting every item.
    if (mask == 0)
        return dist[current][0];

    size_t index = (size_t)mask * n + (current ? current - 1 : 0);
    // Reuse previously calculated subproblems (depot is not cached).
    if (current && memo[index] != -1)
        return memo[index];

    int best = INF;
    for (int j = 1; j <= n; j++) {
        unsigned bit = 1u << (j - 1);
        if (mask & bit) {
            int cost = dist[current][j] + tsp(j, mask ^ bit);
            if (cost < best)
                best = cost;
        }
    }
    if (current)
        memo[index] = best;
    return best;
}

/* Recover the optimal route without allocating a parent table. */
static void reconstructRoute(int *route, unsigned mask) {
    int current = 0;
    route[0] = 0;
    for (int k = 1; k <= n; k++) {
        int target = tsp(current, mask);
        for (int j = 1; j <= n; j++) {
            unsigned bit = 1u << (j - 1);
            if ((mask & bit) &&
                dist[current][j] + tsp(j, mask ^ bit) == target) {
                route[k] = j;
                current = j;
                mask ^= bit;
                break;
            }
        }
    }
    route[n + 1] = 0;
}

int main(void) {
    printf("============================================\n");
    printf("    WAREHOUSE ORDER PICKING OPTIMIZATION\n");
    printf("    DYNAMIC PROGRAMMING (TOP-DOWN TSP)\n");
    printf("============================================\n");
    printf("\nEnter number of items (1-%d): ", MAX_N);
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
        fprintf(stderr, "Invalid number of items.\n");
        return 1;
    }

    printf("\nEnter distance matrix (%d x %d):\n", n + 1, n + 1);
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            if (scanf("%d", &dist[i][j]) != 1 || dist[i][j] < 0 ||
                dist[i][j] > INT_MAX / (n + 1)) {
                fprintf(stderr, "Invalid distance matrix.\n");
                return 1;
            }
        }
    }

    unsigned full = (1u << n) - 1;
    size_t cells = (size_t)(full + 1) * n;
    int *route = malloc((n + 2) * sizeof(int));
    memo = malloc(cells * sizeof(int));
    if (!memo || !route) {
        fprintf(stderr, "Memory allocation failed.\n");
        free(memo);
        free(route);
        return 1;
    }

    printf("\nStarting Dynamic Programming Algorithm...\n");
    fflush(stdout);
    clock_t start = clock();
    for (size_t i = 0; i < cells; i++)
        memo[i] = -1;
    int best = tsp(0, full);
    reconstructRoute(route, full);
    double ms = 1000.0 * (clock() - start) / CLOCKS_PER_SEC;

    // Working arrays only: excludes input matrix and recursion stack.
    size_t bytes = (cells + n + 2) * sizeof(int);
    printf("\n============================================\n");
    printf("       DYNAMIC PROGRAMMING RESULT\n");
    printf("============================================\n");
    printf("Number of Items: %d\n", n);
    printf("Total Picking Distance: %d\n", best);
    printf("Execution Time: %.6f ms\n", ms);
    printf("Working-Array Memory Usage: %.6f KiB (%zu bytes)\n", bytes / 1024.0, bytes);
    printf("Optimal Route: ");
    for (int k = 0; k <= n + 1; k++)
        printf("%d%s", route[k], k == n + 1 ? "\n" : " -> ");
    printf("============================================\n");

    free(memo);
    free(route);
    return 0;
}
