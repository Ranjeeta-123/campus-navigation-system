#include <stdio.h>

#define DEPARTMENT_COUNT 5

static const char *const departments[DEPARTMENT_COUNT] = {
    "CSE",
    "ECE",
    "Library",
    "Mechanical",
    "Administration"
};

static const int graph[DEPARTMENT_COUNT][DEPARTMENT_COUNT] = {
    {0, 1, 1, 0, 0},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 0, 1},
    {0, 1, 0, 0, 1},
    {0, 0, 1, 1, 0}
};

static int find_route(int source, int destination,
                      int route[DEPARTMENT_COUNT], int *route_length)
{
    int visited[DEPARTMENT_COUNT] = {0};
    int parent[DEPARTMENT_COUNT];
    int queue[DEPARTMENT_COUNT];
    int front = 0;
    int rear = 0;

    if (source < 0 || source >= DEPARTMENT_COUNT ||
        destination < 0 || destination >= DEPARTMENT_COUNT)
    {
        return 0;
    }

    for (int i = 0; i < DEPARTMENT_COUNT; i++)
    {
        parent[i] = -1;
    }

    visited[source] = 1;
    queue[rear++] = source;

    while (front < rear)
    {
        int current = queue[front++];

        if (current == destination)
        {
            break;
        }

        for (int i = 0; i < DEPARTMENT_COUNT; i++)
        {
            if (graph[current][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if (!visited[destination])
    {
        return 0;
    }

    int count = 0;
    for (int current = destination; current != -1; current = parent[current])
    {
        route[count++] = current;
    }

    *route_length = count;

    for (int i = 0, j = count - 1; i < j; i++, j--)
    {
        int temporary = route[i];
        route[i] = route[j];
        route[j] = temporary;
    }

    return 1;
}

int main(void)
{
    int source;
    int destination;

    printf("COLLEGE CAMPUS NAVIGATION\n");
    printf("------------------------\n");

    printf("\nDepartments:\n");

    for (int i = 0; i < DEPARTMENT_COUNT; i++)
    {
        printf("%d. %s\n", i, departments[i]);
    }

    printf("\nEnter source department number: ");
    if (scanf("%d", &source) != 1)
    {
        printf("Invalid department number!\n");
        return 1;
    }

    printf("Enter destination department number: ");
    if (scanf("%d", &destination) != 1)
    {
        printf("Invalid department number!\n");
        return 1;
    }

    if (source < 0 || source >= DEPARTMENT_COUNT ||
        destination < 0 || destination >= DEPARTMENT_COUNT)
    {
        printf("Invalid department number!\n");
        return 1;
    }

    int route[DEPARTMENT_COUNT];
    int route_length = 0;

    if (!find_route(source, destination, route, &route_length))
    {
        printf("\nNo route found!\n");
        return 0;
    }

    printf("\nRoute between departments:\n");

    for (int i = 0; i < route_length; i++)
    {
        printf("%s", departments[route[i]]);
        if (i + 1 < route_length)
        {
            printf(" -> ");
        }
    }

    printf("\n");
    return 0;
}
