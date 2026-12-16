#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define MAX_N 5000
#define INF (LLONG_MAX / 4)

// Global variables
int n;

long long **dist = NULL;
int *visited = NULL;
int *route = NULL;

long long totalDistance = 0;

// Greedy Nearest-Item-First Algorithm
void greedyTSP(void) {

    int current = 0;

    // Initialize starting depot
    visited[0] = 1;
    route[0] = 0;

    totalDistance = 0;

    printf("\nStarting Greedy Nearest-Item-First Algorithm...\n");

    clock_t startTime = clock();

    // Visit every item
    for (int count = 1; count <= n; count++) {

        int nearest = -1;
        long long minDistance = INF;

        // Search for nearest unvisited item
        for (int next = 1; next <= n; next++) {

            if (!visited[next] &&
                dist[current][next] < minDistance) {

                minDistance = dist[current][next];

                nearest = next;
            }
        }

        // Check whether a valid location exists
        if (nearest == -1) {

            printf("No valid route found.\n");

            return;
        }

        // Mark selected item as visited
        visited[nearest] = 1;

        // Store selected item in route
        route[count] = nearest;

        // Update total picking distance
        totalDistance += dist[current][nearest];

        // Update current location
        current = nearest;
    }

    // Return to starting depot
    totalDistance += dist[current][0];

    route[n + 1] = 0;

    clock_t endTime = clock();
    double elapsedMs = ((double)(endTime - startTime) / CLOCKS_PER_SEC) * 1000.0;
    // Working memory = arrays the algorithm creates (input matrix excluded)
    size_t memoryBytes = (size_t)(n + 1) * sizeof(int)   // visited
                       + (size_t)(n + 2) * sizeof(int);  // route

    // Display results
    printf("\n============================================\n");
    printf("       GREEDY ALGORITHM RESULT\n");
    printf("============================================\n");

    printf("Number of Items: %d\n", n);

    printf("Total Picking Distance: %lld\n",
           totalDistance);

    printf("Execution Time: %.6f ms\n", elapsedMs);
    printf("Working-Array Memory Usage: %.6f KiB (%zu bytes)\n",
           memoryBytes / 1024.0, memoryBytes);

    printf("Greedy Route: ");

    for (int i = 0; i <= n + 1; i++) {

        printf("%d", route[i]);

        if (i < n + 1) {

            printf(" -> ");
        }
    }

    printf("\n");

    printf("============================================\n");
}

// Main function
int main(void) {

    printf("============================================\n");
    printf("    WAREHOUSE ORDER PICKING OPTIMIZATION\n");
    printf("    GREEDY NEAREST-ITEM-FIRST ALGORITHM\n");
    printf("============================================\n");

    // Input number of items
    printf("\nEnter number of items (1-%d): ", MAX_N);
    fflush(stdout);

    if (scanf("%d", &n) != 1 ||
        n < 1 || n > MAX_N) {

        printf("Invalid number of items.\n");

        return 1;
    }

    // Allocate memory dynamically
    dist = malloc((size_t)(n + 1) * sizeof(long long *));
    visited = calloc((size_t)(n + 1), sizeof(int));
    route = malloc((size_t)(n + 2) * sizeof(int));
    if (dist == NULL || visited == NULL || route == NULL) {
        printf("Memory allocation failed.\n");
        free(dist);
        free(visited);
        free(route);
        return 1;
    }
    for (int i = 0; i <= n; i++) {
        dist[i] = malloc((size_t)(n + 1) * sizeof(long long));
        if (dist[i] == NULL) {
            printf("Memory allocation failed.\n");
            for (int k = 0; k < i; k++) free(dist[k]);
            free(dist);
            free(visited);
            free(route);
            return 1;
        }
    }

    // Input distance matrix
    printf("\nEnter distance matrix (%d x %d):\n",
           n + 1, n + 1);

    for (int i = 0; i <= n; i++) {

        for (int j = 0; j <= n; j++) {

            if (scanf("%lld", &dist[i][j]) != 1 ||
                dist[i][j] < 0 || dist[i][j] > LLONG_MAX / (n + 2)) {

                fprintf(stderr, "Invalid distance matrix.\n");
                for (int k = 0; k <= n; k++) free(dist[k]);
                free(dist);
                free(visited);
                free(route);
                return 1;
            }
        }
    }

    // Execute Greedy algorithm
    greedyTSP();

    for (int i = 0; i <= n; i++) {
        free(dist[i]);
    }
    free(dist);
    free(visited);
    free(route);

    return 0;
}
