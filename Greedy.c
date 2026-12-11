
#include <stdio.h>
#include <limits.h>

#define MAX_N 10
#define INF (LLONG_MAX / 4)

int n;
long long dist[MAX_N + 1][MAX_N + 1];

int visited[MAX_N + 1];
int route[MAX_N + 1];

long long totalDistance = 0;

void greedyTSP() {

    int current = 0;

    // Start from depot
    visited[0] = 1;
    route[0] = 0;

    printf("\nStarting Greedy Algorithm...\n");

    // Visit all locations
    for (int count = 1; count <= n; count++) {

        int nearest = -1;
        long long minDistance = INF;

        // Find nearest unvisited location
        for (int next = 1; next <= n; next++) {

            if (!visited[next] &&
                dist[current][next] < minDistance) {

                minDistance = dist[current][next];
                nearest = next;
            }
        }

        // No valid next location
        if (nearest == -1) {
            printf("No valid route found.\n");
            return;
        }

        // Visit nearest location
        visited[nearest] = 1;

        route[count] = nearest;

        totalDistance += dist[current][nearest];

        current = nearest;
    }

    // Return to depot
    totalDistance += dist[current][0];

    route[n + 1] = 0;

    // Display results
    printf("\n===== GREEDY RESULT =====\n");

    printf("Total Distance: %lld\n", totalDistance);

    printf("Route: ");

    for (int i = 0; i <= n + 1; i++) {

        printf("%d", route[i]);

        if (i < n + 1) {
            printf(" -> ");
        }
    }

    printf("\n");
}

int main() {

    printf("Enter number of locations: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
        printf("Invalid number of locations (1-%d).\n", MAX_N);
        return 1;
    }

    printf("Enter distance matrix:\n");

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {

            if (scanf("%lld", &dist[i][j]) != 1 ||
                dist[i][j] < 0) {
                printf("Invalid distance matrix.\n");
                return 1;
            }
        }
    }

    greedyTSP();

    return 0;
}
