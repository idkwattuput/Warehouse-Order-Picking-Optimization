#include <stdio.h>
#include <limits.h>

#define MAX_N 10
#define INF LLONG_MAX

int n;
int dist[MAX_N + 1][MAX_N + 1];

int visited[MAX_N + 1];
int currentRoute[MAX_N + 1];
int bestRoute[MAX_N + 1];

long long minDistance = INF;

void bruteForce(int current, int count, long long totalDistance) {

    // All locations have been visited
    if (count == n) {

        // Return to the depot
        long long finalDistance =
            totalDistance + dist[current][0];

        if (finalDistance < minDistance) {

            minDistance = finalDistance;

            for (int i = 0; i < n; i++) {
                bestRoute[i] = currentRoute[i];
            }
        }

        return;
    }

    // Try every unvisited location
    for (int next = 1; next <= n; next++) {

        if (!visited[next]) {

            visited[next] = 1;
            currentRoute[count] = next;

            bruteForce(
                next,
                count + 1,
                totalDistance + dist[current][next]
            );

            // Backtrack
            visited[next] = 0;
        }
    }
}

int main() {

    printf("Enter number of locations: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) return 1;

    printf("Enter distance matrix:\n");

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            scanf("%d", &dist[i][j]);
        }
    }

    // Start brute force from depot (0)
    visited[0] = 1;

    bruteForce(0, 0, 0);

    printf("\n===== BRUTE FORCE RESULT =====\n");

    printf("Minimum Distance: %lld\n", minDistance);

    printf("Optimal Route: 0");

    for (int i = 0; i < n; i++) {
        printf(" -> %d", bestRoute[i]);
    }

    printf(" -> 0\n");

    return 0;
}
