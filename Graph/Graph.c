

#include <stdio.h>

#define MAX 20

int graph[MAX][MAX];
int visited[MAX];
int n;

void createGraph() {
    int i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }
}

void displayGraph() {
    int i, j;

    printf("\nAdjacency Matrix:\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void insertEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;

    printf("Edge inserted successfully.\n");
}

void deleteEdge(int u, int v) {
    graph[u][v] = 0;
    graph[v][u] = 0;

    printf("Edge deleted successfully.\n");
}

void DFS(int v) {
    int i;

    visited[v] = 1;
    printf("%d ", v);

    for (i = 0; i < n; i++) {
        if (graph[v][i] == 1 && !visited[i]) {
            DFS(i);
        }
    }
}

void BFS(int start) {
    int queue[MAX];
    int front = 0, rear = 0;
    int i, v;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        v = queue[front++];
        printf("%d ", v);

        for (i = 0; i < n; i++) {
            if (graph[v][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

int main() {
    int choice, u, v, i;

    while (1) {
        printf("\n\n--- GRAPH OPERATIONS ---");
        printf("\n1. Create Graph");
        printf("\n2. Display Graph");
        printf("\n3. Insert Edge");
        printf("\n4. Delete Edge");
        printf("\n5. DFS Traversal");
        printf("\n6. BFS Traversal");
        printf("\n7. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createGraph();
                break;

            case 2:
                displayGraph();
                break;

            case 3:
                printf("Enter two vertices: ");
                scanf("%d%d", &u, &v);

                if (u >= 0 && u < n && v >= 0 && v < n)
                    insertEdge(u, v);
                else
                    printf("Invalid vertices!\n");
                break;

            case 4:
                printf("Enter two vertices: ");
                scanf("%d%d", &u, &v);

                if (u >= 0 && u < n && v >= 0 && v < n)
                    deleteEdge(u, v);
                else
                    printf("Invalid vertices!\n");
                break;

            case 5:
                printf("Enter starting vertex: ");
                scanf("%d", &v);

                if (v < 0 || v >= n) {
                    printf("Invalid vertex!\n");
                    break;
                }

                for (i = 0; i < n; i++)
                    visited[i] = 0;

                printf("DFS Traversal: ");
                DFS(v);
                break;

            case 6:
                printf("Enter starting vertex: ");
                scanf("%d", &v);

                if (v < 0 || v >= n) {
                    printf("Invalid vertex!\n");
                    break;
                }

                printf("BFS Traversal: ");
                BFS(v);
                break;

            case 7:
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
