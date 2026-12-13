#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define MAX_N 18
#define INF (LLONG_MAX / 4)

int main() {
    int n;

    scanf("%d", &n);

    if (n < 1 || n > MAX_N) {
        printf("Invalid number of locations.\n");
        return 1;
    }

    int dist[MAX_N + 1][MAX_N + 1];

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            scanf("%d", &dist[i][j]);
        }
    }

    int totalMasks = 1 << n;

    long long *dp = malloc(
        (size_t)totalMasks * n * sizeof(long long)
    );

    int *parent = malloc(
        (size_t)totalMasks * n * sizeof(int)
    );

    if (dp == NULL || parent == NULL) {
        printf("Memory allocation failed.\n");
        free(dp);
        free(parent);
        return 1;
    }

    clock_t startTime = clock();

    for (int i = 0; i < totalMasks * n; i++) {
        dp[i] = INF;
        parent[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        int mask = 1 << i;
        dp[mask * n + i] = dist[0][i + 1];
    }

    for (int mask = 1; mask < totalMasks; mask++) {

        for (int i = 0; i < n; i++) {

            if (!(mask & (1 << i))) {
                continue;
            }

            int previousMask = mask ^ (1 << i);

            for (int j = 0; j < n; j++) {

                if (!(previousMask & (1 << j))) {
                    continue;
                }

                long long candidate =
                    dp[previousMask * n + j] +
                    dist[j + 1][i + 1];

                if (candidate < dp[mask * n + i]) {
                    dp[mask * n + i] = candidate;
                    parent[mask * n + i] = j;
                }
            }
        }
    }

    int fullMask = totalMasks - 1;
    long long minDistance = INF;
    int lastLocation = -1;

    for (int i = 0; i < n; i++) {

        long long candidate =
            dp[fullMask * n + i] + dist[i + 1][0];

        if (candidate < minDistance) {
            minDistance = candidate;
            lastLocation = i;
        }
    }

    int route[MAX_N];
    int routeSize = 0;
    int mask = fullMask;
    int current = lastLocation;

    while (current != -1) {
        route[routeSize++] = current + 1;

        int previous = parent[mask * n + current];

        mask ^= (1 << current);
        current = previous;
    }

    clock_t endTime = clock();
    double elapsedMs = ((double)(endTime - startTime) / CLOCKS_PER_SEC) * 1000.0;
        // Working memory = arrays the algorithm creates (input matrix excluded)
    size_t memoryBytes = (size_t)totalMasks * n * (sizeof(long long) + sizeof(int))  // dp + parent
                       + (size_t)MAX_N * sizeof(int);        // route
    
    printf("\nMinimum distance: %lld\n", minDistance);
    printf("Execution Time: %.4f ms\n", elapsedMs);
    printf("Memory Usage: %.3f KB (%zu bytes)\n",
           memoryBytes / 1024.0, memoryBytes);

    printf("Optimal route: 0");

    for (int i = routeSize - 1; i >= 0; i--) {
        printf(" -> %d", route[i]);
    }

    printf(" -> 0\n");

    free(dp);
    free(parent);

    return 0;
}
