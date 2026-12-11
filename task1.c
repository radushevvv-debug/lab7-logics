#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct Neighbor {
    int vertex;
    struct Neighbor *next;
} Neighbor;

void *allocate_array(size_t count, size_t item_size)
{
    void *array = calloc(count, item_size);

    if (array == NULL) {
        fprintf(stderr, "Memory allocation error.\n");
        exit(EXIT_FAILURE);
    }

    return array;
}

int read_vertex_count(void)
{
    char input[64];
    char *end;

    printf("Enter the number of vertices: ");
    fflush(stdout);

    if (scanf("%63s", input) != 1) {
        return 0;
    }

    errno = 0;
    long number = strtol(input, &end, 10);

    if (end == input || *end != '\0' || errno == ERANGE ||
        number <= 0 || number > INT_MAX) {
        return 0;
    }

    return (int)number;
}

int **generate_graph(int n)
{
    int **matrix = allocate_array((size_t)n, sizeof(*matrix));

    for (int i = 0; i < n; i++) {
        matrix[i] = allocate_array((size_t)n, sizeof(*matrix[i]));
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int edge = rand() % 2;
            matrix[i][j] = edge;
            matrix[j][i] = edge;
        }
    }

    return matrix;
}

void print_matrix(int **matrix, int n)
{
    puts("\nAdjacency matrix:");
    printf("    ");

    for (int j = 0; j < n; j++) {
        printf(" %3d", j + 1);
    }
    putchar('\n');

    for (int i = 0; i < n; i++) {
        printf("%4d", i + 1);

        for (int j = 0; j < n; j++) {
            printf(" %3d", matrix[i][j]);
        }
        putchar('\n');
    }
}

void free_matrix(int **matrix, int n)
{
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }

    free(matrix);
}

Neighbor **build_lists(int **matrix, int n)
{
    Neighbor **lists = allocate_array((size_t)n, sizeof(*lists));

    for (int i = 0; i < n; i++) {
        lists[i] = NULL;

        for (int j = n - 1; j >= 0; j--) {
            if (matrix[i][j] == 1) {
                Neighbor *node = allocate_array(1, sizeof(*node));
                node->vertex = j;
                node->next = lists[i];
                lists[i] = node;
            }
        }
    }

    return lists;
}

void free_lists(Neighbor **lists, int n)
{
    for (int i = 0; i < n; i++) {
        Neighbor *node = lists[i];

        while (node != NULL) {
            Neighbor *next = node->next;
            free(node);
            node = next;
        }
    }

    free(lists);
}

void dfs_matrix(int **matrix, int n, int vertex, unsigned char *visited)
{
    visited[vertex] = 1;
    printf("%d ", vertex + 1);

    for (int next = 0; next < n; next++) {
        if (matrix[vertex][next] == 1 && !visited[next]) {
            dfs_matrix(matrix, n, next, visited);
        }
    }
}

void dfs_lists(Neighbor **lists, int vertex, unsigned char *visited)
{
    visited[vertex] = 1;
    printf("%d ", vertex + 1);

    for (Neighbor *node = lists[vertex]; node != NULL; node = node->next) {
        if (!visited[node->vertex]) {
            dfs_lists(lists, node->vertex, visited);
        }
    }
}

int main(void)
{
    int n = read_vertex_count();
    if (n == 0) {
        fprintf(stderr, "Enter a positive number of vertices.\n");
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));

    int **matrix = generate_graph(n);
    print_matrix(matrix, n);

    unsigned char *visited = allocate_array((size_t)n, sizeof(*visited));

    puts("\nRecursive DFS (matrix):");
    for (int vertex = 0; vertex < n; vertex++) {
        if (!visited[vertex]) {
            dfs_matrix(matrix, n, vertex, visited);
        }
    }
    putchar('\n');

    Neighbor **lists = build_lists(matrix, n);
    memset(visited, 0, (size_t)n * sizeof(*visited));

    puts("\nRecursive DFS (lists):");
    for (int vertex = 0; vertex < n; vertex++) {
        if (!visited[vertex]) {
            dfs_lists(lists, vertex, visited);
        }
    }
    putchar('\n');

    free_lists(lists, n);
    free(visited);
    free_matrix(matrix, n);
    return EXIT_SUCCESS;
}