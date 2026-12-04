
#include <stdio.h>

#define MAX 100
#define INF 999999

// Find vertex with minimum distance
int minDistance(int dist[], int visited[], int n) {

    int min = INF;
    int minIndex = -1;

    for (int v = 0; v < n; v++) {

        if (!visited[v] && dist[v] <= min) {

            min = dist[v];
            minIndex = v;
        }
    }

    return minIndex;
}

// Dijkstra's Algorithm
void dijkstra(int graph[MAX][MAX], int n, int src) {

    int dist[MAX];
    int visited[MAX];

    // Initialize distances
    for (int i = 0; i < n; i++) {

        dist[i] = INF;
        visited[i] = 0;
    }

    dist[src] = 0;

    // Find shortest paths
    for (int count = 0; count < n - 1; count++) {

        int u = minDistance(dist, visited, n);

        if (u == -1)
            break;

        visited[u] = 1;

        for (int v = 0; v < n; v++) {

            if (!visited[v] &&
                graph[u][v] > 0 &&
                dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // Display shortest distances
    printf("\nShortest distances from source vertex %d:\n",
           src);

    printf("Vertex\tDistance\n");

    for (int i = 0; i < n; i++) {

        if (dist[i] == INF)
            printf("%d\tUnreachable\n", i);

        else
            printf("%d\t%d\n", i, dist[i]);
    }
}

// Main Function
int main() {

    int graph[MAX][MAX];
    int n, src;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of vertices!\n");
        return 1;
    }

    printf("\nEnter adjacency matrix:\n");
    printf("(Enter 0 if there is no edge)\n");

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < n; j++) {

            scanf("%d", &graph[i][j]);

            if (graph[i][j] < 0) {
                printf("Negative weights are not allowed!\n");
                return 1;
            }
        }
    }

    printf("\nEnter source vertex (0 to %d): ", n - 1);
    scanf("%d", &src);

    if (src < 0 || src >= n) {
        printf("Invalid source vertex!\n");
        return 1;
    }

    dijkstra(graph, n, src);

    return 0;
}
