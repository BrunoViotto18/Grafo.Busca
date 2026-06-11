#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "console.h"
#include "linkedlist.h"

typedef struct WeightedGraph WeightedGraph;

struct WeightedGraph
{
    int **matrix;
    int length;
};

typedef enum MenuOption MenuOption;

enum MenuOption
{
    MENU_SHOW_MATRIX = 1,
    MENU_BFS = 2,
    MENU_DFS = 3,
    MENU_SHORT_PATH = 4,
    MENU_EXIT = 5
};

// Graph functions
static WeightedGraph *graph_new();
static void graph_populate(WeightedGraph *graph);
static void graph_free(WeightedGraph *graph);
static bool linkedlist_compare_int(const void *a, const void *b);

// App public functions
static void run(WeightedGraph *graph);
static MenuOption menu();
static void print_matrix(WeightedGraph *graph);
static void execute_bfs(WeightedGraph *graph);
static void execute_dfs(WeightedGraph *graph);
static void execute_dijkstra(WeightedGraph *graph);

// App private functions
static void execute_dfs_recursive(WeightedGraph *graph, int vertex, LinkedList *path);
static void print_path(LinkedList *path);
static void print_shortest_path(const int *previous, int destination);

// App private functions
static int read_int(char *message, char *error);

int main(void)
{
    WeightedGraph *graph = graph_new();

    if (graph == NULL)
    {
        printf("Falha para alocar o grafo");
        return 1;
    }

    graph_populate(graph);

    run(graph);

    graph_free(graph);

    return 0;
}

WeightedGraph *graph_new()
{
    char buffer[8];

    int vertex_count;
    while (true)
    {
        printf("Digite o número de cruzamentos/vértices: ");
        fgets(buffer, sizeof(buffer), stdin);

        console_clear();

        if (sscanf(buffer, "%d", &vertex_count) != 1)
        {
            printf("Número de cruzamentos/vértices inválido, tente novamente!");
            console_wait_for_enter();
            console_clear();
            continue;
        }

        if (vertex_count < 6)
        {
            printf("Número de cruzamentos/vértices deve ser no mínimo 6, tente novamente!");
            console_wait_for_enter();
            console_clear();
            continue;
        }

        break;
    }

    WeightedGraph *graph = malloc(sizeof(WeightedGraph));

    if (graph == NULL)
    {
        return NULL;
    }

    graph->matrix = malloc(vertex_count * sizeof(int *));

    if (graph->matrix == NULL)
    {
        free(graph);
        return NULL;
    }

    for (int i = 0; i < vertex_count; i++)
    {
        graph->matrix[i] = calloc(vertex_count, sizeof(int));

        if (graph->matrix[i] == NULL)
        {
            for (int j = 0; j < i; j++)
            {
                free(graph->matrix[j]);
            }
            free(graph->matrix);
            free(graph);

            return NULL;
        }
    }

    graph->length = vertex_count;

    return graph;
}

void graph_populate(WeightedGraph *graph)
{
    int paths[][3] = {{2, 4, 10}, {3, 5, 7}, {1, 3, 9}, {3, 4, 6}, {2, 1, 5}, {0, 5, 2}, {4, 0, 8}, {2, 3, 3}};

    for (long unsigned int i = 0; i < sizeof(paths) / sizeof(paths[0]); i++)
    {
        graph->matrix[paths[i][0]][paths[i][1]] = paths[i][2];
        graph->matrix[paths[i][1]][paths[i][0]] = paths[i][2];
    }
}

void graph_free(WeightedGraph *graph)
{
    for (int i = 0; i < graph->length; i++)
    {
        free(graph->matrix[i]);
    }

    free(graph->matrix);

    free(graph);
}

bool linkedlist_compare_int(const void *a, const void *b)
{
    int x = *(int *)a;
    int y = *(int *)b;

    return x == y;
}

void run(WeightedGraph *graph)
{
    while (true)
    {
        MenuOption option = menu();

        console_clear();

        switch (option)
        {
        case MENU_SHOW_MATRIX:
            print_matrix(graph);
            break;

        case MENU_BFS:
            execute_bfs(graph);
            break;

        case MENU_DFS:
            execute_dfs(graph);
            break;

        case MENU_SHORT_PATH:
            execute_dijkstra(graph);
            break;

        case MENU_EXIT:
            return;
        }

        console_clear();
    }
}

MenuOption menu()
{
    while (true)
    {
        printf("[ 1 ] Exibir matriz de adjacência\n");
        printf("[ 2 ] Executar BFS\n");
        printf("[ 3 ] Executar DFS\n");
        printf("[ 4 ] Encontrar menor caminho (Dijkstra)\n");
        printf("[ 5 ] Sair\n");

        char buffer[8] = {0};
        printf("Selecione uma opção: ");
        fgets(buffer, sizeof(buffer), stdin);

        console_clear();

        int option;
        if (sscanf(buffer, "%d", &option) != 1 || option < 1 || option > 5)
        {
            printf("Valor inválido, tente novamente!\n");
            console_wait_for_enter();
            console_clear();
            continue;
        }

        return option;
    }
}

void print_matrix(WeightedGraph *graph)
{
    printf("Rua\t\t");
    for (int i = 0; i < graph->length; i++)
    {
        printf("%d\t", i);
    }
    printf("\n\n");

    for (int i = 0; i < graph->length; i++)
    {
        printf("Rua %d\t\t", i);
        for (int j = 0; j < graph->length; j++)
        {
            printf("%d\t", graph->matrix[i][j]);
        }

        printf("\n");
    }

    printf("\n");

    console_wait_for_enter();
}

void execute_bfs(WeightedGraph *graph)
{
    int start;
    while (true)
    {
        start = read_int("Digite o vértice inicial: ", "Valor de vértice inválido, tente novamente!");

        if (start < 0 || start >= graph->length)
        {
            printf("Valor de vértice inválido, tente novamente!\n");
            continue;
        }

        break;
    }

    LinkedList *visited_nodes;
    linkedlist_new(&visited_nodes, sizeof(int), linkedlist_compare_int, NULL);
    linkedlist_append(visited_nodes, &start);

    LinkedList *queue;
    linkedlist_new(&queue, sizeof(int), linkedlist_compare_int, NULL);
    linkedlist_append(queue, &start);
    size_t queue_count = 1;
    while (queue_count != 0)
    {
        int vertex;
        linkedlist_get(queue, 0, &vertex);
        linkedlist_remove_first(queue);

        for (int i = 0; i < graph->length; i++)
        {
            if (graph->matrix[vertex][i] == 0)
            {
                continue;
            }

            bool exists;
            linkedlist_exists(visited_nodes, &i, &exists);

            if (exists)
            {
                continue;
            }

            linkedlist_append(queue, &i);
            linkedlist_append(visited_nodes, &i);
        }

        linkedlist_getcount(queue, &queue_count);
    }
    linkedlist_free(queue);

    LinkedListIterator *iterator;
    linkedlist_iterator_new(visited_nodes, &iterator);
    int vertex;
    while (linkedlist_iterator_next(iterator, &vertex) == LINKEDLIST_ITERATOR_OK)
    {
        printf("Rua %d\n", vertex);
    }
    linkedlist_iterator_free(iterator);

    linkedlist_free(visited_nodes);

    printf("\n");
    console_wait_for_enter();
}

void execute_dfs(WeightedGraph *graph)
{
    int start;
    while (true)
    {
        start = read_int(
            "Digite o vértice inicial: ",
            "Valor de vértice inválido, tente novamente!");

        if (start < 0 || start >= graph->length)
        {
            printf("Valor de vértice inválido, tente novamente!\n");
            continue;
        }

        break;
    }

    LinkedList *path;
    linkedlist_new(
        &path,
        sizeof(int),
        linkedlist_compare_int,
        NULL);

    execute_dfs_recursive(graph, start, path);

    linkedlist_free(path);

    printf("\n");
    console_wait_for_enter();
}

void execute_dijkstra(WeightedGraph *graph)
{
    int start;
    while (true)
    {
        start = read_int(
            "Digite o vértice inicial: ",
            "Valor de vértice inválido, tente novamente!");

        if (start < 0 || start >= graph->length)
        {
            printf("Valor de vértice inválido, tente novamente!\n");
            continue;
        }

        break;
    }

    int destination;
    while (true)
    {
        destination = read_int(
            "Digite o vértice de destino: ",
            "Valor de vértice inválido, tente novamente!");

        if (destination < 0 || destination >= graph->length)
        {
            printf("Valor de vértice inválido, tente novamente!\n");
            continue;
        }

        break;
    }

    int *distances = malloc(
        graph->length * sizeof(*distances));

    int *previous = malloc(
        graph->length * sizeof(*previous));

    bool *visited = calloc(
        graph->length,
        sizeof(*visited));

    if (
        distances == NULL ||
        previous == NULL ||
        visited == NULL)
    {
        free(distances);
        free(previous);
        free(visited);

        printf("Falha ao alocar memória para executar o Dijkstra.\n");
        console_wait_for_enter();
        return;
    }

    for (int i = 0; i < graph->length; i++)
    {
        distances[i] = INT_MAX;
        previous[i] = -1;
    }

    distances[start] = 0;
    for (int iteration = 0; iteration < graph->length; iteration++)
    {
        int vertex = -1;
        int shortest_distance = INT_MAX;

        for (int i = 0; i < graph->length; i++)
        {
            if (visited[i])
            {
                continue;
            }

            if (distances[i] < shortest_distance)
            {
                shortest_distance = distances[i];
                vertex = i;
            }
        }

        if (vertex == -1)
        {
            break;
        }

        visited[vertex] = true;

        if (vertex == destination)
        {
            break;
        }

        for (int neighbor = 0; neighbor < graph->length; neighbor++)
        {
            int weight = graph->matrix[vertex][neighbor];

            if (weight == 0)
            {
                continue;
            }

            if (visited[neighbor])
            {
                continue;
            }

            int new_distance = distances[vertex] + weight;

            if (new_distance < distances[neighbor])
            {
                distances[neighbor] = new_distance;
                previous[neighbor] = vertex;
            }
        }
    }

    if (distances[destination] == INT_MAX)
    {
        printf("Não existe caminho entre os vértices %d e %d.\n", start, destination);
    }
    else
    {
        printf("%d\n", distances[destination]);
        print_shortest_path(previous, destination);
    }

    free(visited);
    free(previous);
    free(distances);

    printf("\n");
    console_wait_for_enter();
}

void execute_dfs_recursive(
    WeightedGraph *graph,
    int vertex,
    LinkedList *path)
{
    linkedlist_append(path, &vertex);

    size_t path_count;
    linkedlist_getcount(path, &path_count);

    if (path_count > 1)
    {
        print_path(path);
    }

    for (int i = 0; i < graph->length; i++)
    {
        if (graph->matrix[vertex][i] == 0)
        {
            continue;
        }

        bool exists;
        linkedlist_exists(path, &i, &exists);
        if (exists)
        {
            continue;
        }

        execute_dfs_recursive(graph, i, path);
    }

    linkedlist_remove_last(path);
}

void print_path(LinkedList *path)
{
    LinkedListIterator *iterator;
    linkedlist_iterator_new(path, &iterator);

    size_t path_count;
    linkedlist_getcount(path, &path_count);

    size_t index = 0;
    int vertex;

    while (
        linkedlist_iterator_next(iterator, &vertex) == LINKEDLIST_ITERATOR_OK)
    {
        printf("%d", vertex);

        if (index < path_count - 1)
        {
            printf(" -> ");
        }

        index++;
    }

    printf("\n");

    linkedlist_iterator_free(iterator);
}

void print_shortest_path(const int *previous, int destination)
{
    LinkedList *path;

    linkedlist_new(&path, sizeof(int), linkedlist_compare_int, NULL);

    int vertex = destination;
    while (vertex != -1)
    {
        linkedlist_append(path, &vertex);

        vertex = previous[vertex];
    }

    size_t path_count;
    linkedlist_getcount(path, &path_count);

    for (size_t i = path_count; i > 0; i--)
    {
        linkedlist_get(path, i - 1, &vertex);

        printf("%d", vertex);

        if (i > 1)
        {
            printf(" -> ");
        }
    }

    printf("\n");

    linkedlist_free(path);
}

int read_int(char *message, char *error)
{
    char buffer[8] = {0};
    while (true)
    {
        printf(message);
        fgets(buffer, sizeof(buffer), stdin);

        int value;
        if (sscanf(buffer, "%d", &value) != 1)
        {
            printf(error);
            printf("\n\n");
            continue;
        }

        return value;
    }
}
