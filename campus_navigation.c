#include <stdio.h>
#include <string.h>

#define V 5

char *department[V] = {
    "CSE",
    "ECE",
    "Library",
    "Mechanical",
    "Administration"
};

int graph[V][V] = {
    {0, 1, 1, 0, 0},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 0, 1},
    {0, 1, 0, 0, 1},
    {0, 0, 1, 1, 0}
};

void BFS(int source, int destination)
{
    int visited[V] = {0};
    int parent[V];
    int queue[V];
    int front = 0, rear = 0;
    int i, current, path[V], count = 0;

    for (i = 0; i < V; i++)
        parent[i] = -1;

    visited[source] = 1;
    queue[rear++] = source;

    while (front < rear)
    {
        current = queue[front++];

        if (current == destination)
            break;

        for (i = 0; i < V; i++)
        {
            if (graph[current][i] == 1 &&
                visited[i] == 0)
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if (!visited[destination])
    {
        printf("\nNo route found!\n");
        return;
    }

    current = destination;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    printf("\nRoute between departments:\n");

    for (i = count - 1; i >= 0; i--)
    {
        printf("%s", department[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\n");
}

int main()
{
    int source, destination, i;

    printf("COLLEGE CAMPUS NAVIGATION\n");
    printf("------------------------\n");

    printf("\nDepartments:\n");

    for (i = 0; i < V; i++)
        printf("%d. %s\n", i, department[i]);

    printf("\nEnter source department number: ");
    scanf("%d", &source);

    printf("Enter destination department number: ");
    scanf("%d", &destination);

    if (source < 0 || source >= V ||
        destination < 0 || destination >= V)
    {
        printf("Invalid department number!\n");
        return 1;
    }

    BFS(source, destination);

    return 0;
}
