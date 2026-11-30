
#include <stdio.h>
#include <limits.h>

#define MAX 100

int main() {
    int n, graph[MAX][MAX];
    int key[MAX], parent[MAX], visited[MAX] = {0};
    int totalCost = 0;

    printf("Enter number of vertices: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter adjacency matrix (0 for no edge):\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &graph[i][j]) != 1 ||
                graph[i][j] < 0) {
                printf("Invalid edge weight.\n");
                return 1;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        key[i] = INT_MAX;
        parent[i] = -1;
    }

    key[0] = 0;

    for (int count = 0; count < n; count++) {
        int min = INT_MAX;
        int u = -1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && key[v] < min) {
                min = key[v];
                u = v;
            }
        }

        if (u == -1) {
            printf("Graph is disconnected. MST not possible.\n");
            return 0;
        }

        visited[u] = 1;

        if (parent[u] != -1) {
            printf("%d - %d : %d\n",
                   parent[u], u, graph[parent[u]][u]);
            totalCost += graph[parent[u]][u];
        }

        for (int v = 0; v < n; v++) {
            if (graph[u][v] > 0 &&
                !visited[v] &&
                graph[u][v] < key[v]) {

                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("Minimum Spanning Tree Cost: %d\n", totalCost);

    return 0;
}
