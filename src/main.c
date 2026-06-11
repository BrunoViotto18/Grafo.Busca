#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "console.h"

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

static WeightedGraph *graph_new();
static void graph_populate(WeightedGraph *graph);
static void graph_free(WeightedGraph *graph);

static void run();
static MenuOption menu();
static void show_matrix();
static void execute_bfs();
static void execute_dfs();
static void execute_dijkstra();

int main(void)
{
    WeightedGraph *graph = graph_new();

    if (graph == NULL)
    {
        printf("Falha para alocar o grafo");
        return 1;
    }

    graph_populate(graph);

    run();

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

    int vertexex_bytes = vertex_count * sizeof(int);

    graph->matrix = malloc(vertexex_bytes);

    if (graph->matrix == NULL)
    {
        free(graph);
        return NULL;
    }

    for (int i = 0; i < vertex_count; i++)
    {
        graph->matrix[i] = malloc(vertexex_bytes);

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
    (void)graph;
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

void run()
{
    while (true)
    {
        MenuOption option = menu();

        switch (option)
        {
        case MENU_SHOW_MATRIX:
            show_matrix();
            break;

        case MENU_BFS:
            execute_bfs();
            break;

        case MENU_DFS:
            execute_dfs();
            break;

        case MENU_SHORT_PATH:
            execute_dijkstra();
            break;

        case MENU_EXIT:
            return;
        }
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

void show_matrix()
{
}

void execute_bfs()
{
}

void execute_dfs()
{
}

void execute_dijkstra()
{
}
