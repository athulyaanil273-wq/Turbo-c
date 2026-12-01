
#include <stdio.h>

#define MAX 100
#define INF 1000000000

int main() {
    int n;
    int dist[MAX][MAX];

    printf("Enter number of vertices: ");

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter adjacency matrix (-1 for no edge):\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &dist[i][j]) != 1) {
                printf("Invalid input.\n");
                return 1;
            }

            if (i == j)
                dist[i][j] = 0;
            else if (dist[i][j] == -1)
                dist[i][j] = INF;
        }
    }

    // Floyd-Warshall algorithm
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                if (dist[i][k] != INF &&
                    dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {

                    dist[i][j] =
                        dist[i][k] + dist[k][j];
                }
            }
        }
    }

    // Check for negative-weight cycles
    for (int i = 0; i < n; i++) {
        if (dist[i][i] < 0) {
            printf("Negative-weight cycle detected.\n");
            return 0;
        }
    }

    printf("\nShortest Distance Matrix:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF)
                printf("%7s", "INF");
            else
                printf("%7d", dist[i][j]);
        }
        printf("\n");
    }

    return 0;
}
