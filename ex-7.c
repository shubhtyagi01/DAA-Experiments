
#include <stdio.h>
#include <time.h>

#define MAX 100
#define INF 999999

struct Edge {
    int src, dest, weight;
};

// BELLMAN-FORD ALGORITHM
void bellmanFord(struct Edge edges[], int V,
                 int E, int src) {

    int dist[MAX];

    for (int i = 0; i < V; i++)
        dist[i] = INF;

    dist[src] = 0;

    // Relax all edges V-1 times
    for (int i = 1; i < V; i++) {

        for (int j = 0; j < E; j++) {

            int u = edges[j].src;
            int v = edges[j].dest;
            int w = edges[j].weight;

            if (dist[u] != INF &&
                dist[u] + w < dist[v]) {

                dist[v] = dist[u] + w;
            }
        }
    }

    // Check for negative weight cycle
    for (int j = 0; j < E; j++) {

        int u = edges[j].src;
        int v = edges[j].dest;
        int w = edges[j].weight;

        if (dist[u] != INF &&
            dist[u] + w < dist[v]) {

            printf("\nNegative weight cycle detected!\n");
            return;
        }
    }

    printf("\nBellman-Ford Results:\n");
    printf("Vertex\tDistance\n");

    for (int i = 0; i < V; i++) {

        if (dist[i] == INF)
            printf("%d\tUnreachable\n", i);

        else
            printf("%d\t%d\n", i, dist[i]);
    }
}

// DIJKSTRA'S ALGORITHM
void dijkstra(int graph[MAX][MAX], int V, int src) {

    int dist[MAX], visited[MAX];

    for (int i = 0; i < V; i++) {

        dist[i] = INF;
        visited[i] = 0;
    }

    dist[src] = 0;

    for (int count = 0; count < V; count++) {

        int min = INF;
        int u = -1;

        // Find minimum distance vertex
        for (int i = 0; i < V; i++) {

            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        // Update adjacent vertices
        for (int v = 0; v < V; v++) {

            if (!visited[v] &&
                graph[u][v] > 0 &&
                dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printf("\nDijkstra Results:\n");
    printf("Vertex\tDistance\n");

    for (int i = 0; i < V; i++) {

        if (dist[i] == INF)
            printf("%d\tUnreachable\n", i);

        else
            printf("%d\t%d\n", i, dist[i]);
    }
}

// MAIN FUNCTION
int main() {

    int V, E, src;
    int graph[MAX][MAX] = {0};
    struct Edge edges[MAX * MAX];

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    if (V < 1 || V > MAX) {
        printf("Invalid number of vertices!\n");
        return 1;
    }

    printf("Enter number of edges: ");
    scanf("%d", &E);

    if (E < 0 || E > MAX * MAX) {
        printf("Invalid number of edges!\n");
        return 1;
    }

    printf("\nEnter source, destination and weight:\n");

    for (int i = 0; i < E; i++) {

        scanf("%d %d %d",
              &edges[i].src,
              &edges[i].dest,
              &edges[i].weight);

        int u = edges[i].src;
        int v = edges[i].dest;
        int w = edges[i].weight;

        if (u < 0 || u >= V || v < 0 || v >= V) {
            printf("Invalid vertex!\n");
            return 1;
        }

        if (w < 0) {
            printf("Dijkstra requires non-negative weights.\n");
        }

        if (w == 0) {
            printf("Zero weight edges are not supported by this comparison.\n");
            return 1;
        }

        graph[u][v] = w;
    }

    printf("\nEnter source vertex: ");
    scanf("%d", &src);

    if (src < 0 || src >= V) {
        printf("Invalid source vertex!\n");
        return 1;
    }

    // Bellman-Ford
    clock_t start = clock();

    bellmanFord(edges, V, E, src);

    clock_t end = clock();

    double bfTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    // Dijkstra
    int hasNegative = 0;

    for (int i = 0; i < E; i++) {
        if (edges[i].weight < 0)
            hasNegative = 1;
    }

    if (!hasNegative) {

        start = clock();

        dijkstra(graph, V, src);

        end = clock();

        double dTime =
            (double)(end - start) / CLOCKS_PER_SEC;

        printf("\n--- PERFORMANCE COMPARISON ---\n");

        printf("Bellman-Ford Time: %f seconds\n", bfTime);

        printf("Dijkstra Time: %f seconds\n", dTime);
    }
    else {
        printf("\nDijkstra skipped because negative edges exist.\n");
        printf("Bellman-Ford Time: %f seconds\n", bfTime);
    }

    return 0;
}
