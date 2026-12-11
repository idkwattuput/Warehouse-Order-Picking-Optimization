#include <stdio.h>
#include <limits.h>

#define MAX_N 18
#define INF (LLONG_MAX / 4)

// Global variables
int n;

long long dist[MAX_N + 1][MAX_N + 1];

int visited[MAX_N + 1];
int route[MAX_N + 2];

long long totalDistance = 0;

// Greedy Nearest-Item-First Algorithm
void greedyTSP() {

    int current = 0;

    // Initialize starting depot
    visited[0] = 1;
    route[0] = 0;

    totalDistance = 0;

    printf("\nStarting Greedy Nearest-Item-First Algorithm...\n");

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

    // Display results
    printf("\n====================================\n");
    printf("       GREEDY ALGORITHM RESULT\n");
    printf("====================================\n");

    printf("Number of Items: %d\n", n);

    printf("Total Picking Distance: %lld\n",
           totalDistance);

    printf("Optimal Route: ");

    for (int i = 0; i <= n + 1; i++) {

        printf("%d", route[i]);

        if (i < n + 1) {

            printf(" -> ");
        }
    }

    printf("\n");

    printf("====================================\n");
}

// Main function
int main() {

    printf("====================================\n");
    printf(" WAREHOUSE ORDER PICKING OPTIMIZATION\n");
    printf(" GREEDY NEAREST-ITEM-FIRST ALGORITHM\n");
    printf("====================================\n");

    // Input number of items
    printf("\nEnter number of items (1-18): ");

    if (scanf("%d", &n) != 1 ||
        n < 1 || n > MAX_N) {

        printf("Invalid number of items.\n");

        return 1;
    }

    // Input distance matrix
    printf("\nEnter distance matrix (%d x %d):\n",
           n + 1, n + 1);

    for (int i = 0; i <= n; i++) {

        for (int j = 0; j <= n; j++) {

            if (scanf("%lld", &dist[i][j]) != 1 ||
                dist[i][j] < 0) {

                printf("Invalid distance matrix.\n");

                return 1;
            }
        }
    }

    // Execute Greedy algorithm
    greedyTSP();

    return 0;
}
