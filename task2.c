#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Frame {
    int vertex;
    int next_neighbor;
} Frame;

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

void dfs_iterative(int **matrix, int n)
{
    unsigned char *visited = allocate_array((size_t)n, sizeof(*visited));
    Frame *stack = allocate_array((size_t)n, sizeof(*stack));

    for (int root = 0; root < n; root++) {
        if (visited[root]) {
            continue;
        }

        int depth = 1;
        stack[0] = (Frame){root, 0};
        visited[root] = 1;
        printf("%d ", root + 1);

        while (depth > 0) {
            Frame *current = &stack[depth - 1];
            int next = current->next_neighbor;

            while (next < n &&
                   (matrix[current->vertex][next] == 0 || visited[next])) {
                next++;
            }

            if (next == n) {
                depth--;
                continue;
            }

            current->next_neighbor = next + 1;
            stack[depth++] = (Frame){next, 0};
            visited[next] = 1;
            printf("%d ", next + 1);
        }
    }

    free(stack);
    free(visited);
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

    puts("\nIterative DFS (matrix):");
    dfs_iterative(matrix, n);
    putchar('\n');

    free_matrix(matrix, n);
    return EXIT_SUCCESS;
}