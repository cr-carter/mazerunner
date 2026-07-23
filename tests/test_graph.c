#include "mazerunner.h"
#include "unity.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct coord
{
    int x;
    int y;
} coord_t;

size_t
heuristic_test (const void *current_data, const void *goal_data)
{
    if ((NULL == current_data) || (NULL == goal_data))
    {
        return 0;
    }
    const coord_t a = *(const coord_t *)current_data;
    const coord_t b = *(const coord_t *)goal_data;

    int dx = abs(a.x - b.x);
    int dy = abs(a.y - b.y);

    return (size_t)(dx + dy);
}

void
test_mazerunner_search (void)
{
    graph_t *p_graph = mazerunner_create_graph(free);

    mazerunner_add_vertex(p_graph, "A", &(coord_t) { .x = 0, .y = 4 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "B", &(coord_t) { .x = 4, .y = 8 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "D", &(coord_t) { .x = 8, .y = 8 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "G", &(coord_t) { .x = 12, .y = 8 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "I", &(coord_t) { .x = 16, .y = 4 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "H", &(coord_t) { .x = 12, .y = 0 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "F", &(coord_t) { .x = 8, .y = 0 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "C", &(coord_t) { .x = 4, .y = 0 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "E", &(coord_t) { .x = 8, .y = 4 }, sizeof(coord_t));

    mazerunner_add_edge(p_graph, "A", "B", 4);
    mazerunner_add_edge(p_graph, "B", "A", 4);

    mazerunner_add_edge(p_graph, "A", "C", 6);
    mazerunner_add_edge(p_graph, "C", "A", 6);

    mazerunner_add_edge(p_graph, "B", "C", 11);
    mazerunner_add_edge(p_graph, "C", "B", 11);

    mazerunner_add_edge(p_graph, "B", "D", 10);
    mazerunner_add_edge(p_graph, "D", "B", 10);

    mazerunner_add_edge(p_graph, "C", "E", 7);
    mazerunner_add_edge(p_graph, "E", "C", 7);

    mazerunner_add_edge(p_graph, "C", "F", 1);
    mazerunner_add_edge(p_graph, "F", "C", 1);

    mazerunner_add_edge(p_graph, "D", "E", 2);
    mazerunner_add_edge(p_graph, "E", "D", 2);

    mazerunner_add_edge(p_graph, "F", "E", 6);
    mazerunner_add_edge(p_graph, "E", "F", 6);

    mazerunner_add_edge(p_graph, "D", "G", 7);
    mazerunner_add_edge(p_graph, "G", "D", 7);

    mazerunner_add_edge(p_graph, "H", "D", 4);
    mazerunner_add_edge(p_graph, "D", "H", 4);

    mazerunner_add_edge(p_graph, "H", "F", 2);
    mazerunner_add_edge(p_graph, "F", "H", 2);

    mazerunner_add_edge(p_graph, "H", "G", 14);
    mazerunner_add_edge(p_graph, "G", "H", 14);

    mazerunner_add_edge(p_graph, "G", "I", 9);
    mazerunner_add_edge(p_graph, "I", "G", 9);

    mazerunner_add_edge(p_graph, "H", "I", 100);
    mazerunner_add_edge(p_graph, "I", "H", 100);

    printf("This is the graph used in the test:\n");
    printf(
        "    B-10-D - 7 - G\n"
        "   /|    |\\      |\\\n"
        "  4 |    2 \\     | 9\n"
        " /  |    |  \\    |  \\\n"
        "A   11   E   4   14   I\n"
        " \\  |   /|    \\  |  /\n"
        "  6 | 7  6     \\ | 100\n"
        "   \\|/   |      \\|/\n"
        "    C- 1-F - 2 - H\n");

    printf("\n");

    // junk
    mazerunner_add_vertex(p_graph, "j", &(coord_t) { .x = 4, .y = -4 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "k", &(coord_t) { .x = 8, .y = -4 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "l", &(coord_t) { .x = 12, .y = -4 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "m", &(coord_t) { .x = 6, .y = -8 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "n", &(coord_t) { .x = 10, .y = -8 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "o", &(coord_t) { .x = 8, .y = -12 }, sizeof(coord_t));

    mazerunner_add_edge(p_graph, "C", "j", 5);
    mazerunner_add_edge(p_graph, "j", "C", 5);

    mazerunner_add_edge(p_graph, "F", "k", 7);
    mazerunner_add_edge(p_graph, "k", "F", 7);

    mazerunner_add_edge(p_graph, "H", "l", 4);
    mazerunner_add_edge(p_graph, "l", "H", 4);

    mazerunner_add_edge(p_graph, "j", "m", 2);
    mazerunner_add_edge(p_graph, "m", "j", 2);

    mazerunner_add_edge(p_graph, "k", "m", 14);
    mazerunner_add_edge(p_graph, "m", "k", 14);

    mazerunner_add_edge(p_graph, "k", "n", 9);
    mazerunner_add_edge(p_graph, "n", "k", 9);

    mazerunner_add_edge(p_graph, "l", "n", 1);
    mazerunner_add_edge(p_graph, "n", "l", 1);

    mazerunner_add_edge(p_graph, "o", "n", 3);
    mazerunner_add_edge(p_graph, "n", "o", 3);

    mazerunner_add_edge(p_graph, "o", "m", 3);
    mazerunner_add_edge(p_graph, "m", "o", 3);

    mazerunner_add_edge(p_graph, "o", "w", 3);
    mazerunner_add_edge(p_graph, "w", "o", 3);

    mazerunner_add_vertex(p_graph, "p", &(coord_t) { .x = 4, .y = 12 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "q", &(coord_t) { .x = 8, .y = 12 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "r", &(coord_t) { .x = 12, .y = 12 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "s", &(coord_t) { .x = 6, .y = 16 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "t", &(coord_t) { .x = 10, .y = 16 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "u", &(coord_t) { .x = 8, .y = 20 }, sizeof(coord_t));

    mazerunner_add_edge(p_graph, "B", "p", 5);
    mazerunner_add_edge(p_graph, "p", "B", 5);

    mazerunner_add_edge(p_graph, "D", "q", 7);
    mazerunner_add_edge(p_graph, "q", "D", 7);

    mazerunner_add_edge(p_graph, "G", "r", 4);
    mazerunner_add_edge(p_graph, "r", "G", 4);

    mazerunner_add_edge(p_graph, "p", "s", 2);
    mazerunner_add_edge(p_graph, "s", "p", 2);

    mazerunner_add_edge(p_graph, "q", "s", 14);
    mazerunner_add_edge(p_graph, "s", "q", 14);

    mazerunner_add_edge(p_graph, "q", "t", 9);
    mazerunner_add_edge(p_graph, "t", "q", 9);

    mazerunner_add_edge(p_graph, "r", "t", 1);
    mazerunner_add_edge(p_graph, "t", "r", 1);

    mazerunner_add_edge(p_graph, "u", "t", 3);
    mazerunner_add_edge(p_graph, "t", "u", 3);

    mazerunner_add_edge(p_graph, "u", "s", 3);
    mazerunner_add_edge(p_graph, "s", "u", 3);

    mazerunner_add_edge(p_graph, "u", "v", 3);
    mazerunner_add_edge(p_graph, "v", "u", 3);

    mazerunner_add_vertex(p_graph, "v", &(coord_t) { .x = -4, .y = 6 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "w", &(coord_t) { .x = -4, .y = 2 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "x", &(coord_t) { .x = -8, .y = 8 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "y", &(coord_t) { .x = -8, .y = 4 }, sizeof(coord_t));
    mazerunner_add_vertex(p_graph, "z", &(coord_t) { .x = -8, .y = 0 }, sizeof(coord_t));

    mazerunner_add_edge(p_graph, "A", "v", 5);
    mazerunner_add_edge(p_graph, "v", "A", 5);

    mazerunner_add_edge(p_graph, "A", "w", 7);
    mazerunner_add_edge(p_graph, "w", "A", 7);

    mazerunner_add_edge(p_graph, "v", "x", 4);
    mazerunner_add_edge(p_graph, "x", "v", 4);

    mazerunner_add_edge(p_graph, "v", "y", 2);
    mazerunner_add_edge(p_graph, "y", "v", 2);

    mazerunner_add_edge(p_graph, "w", "y", 14);
    mazerunner_add_edge(p_graph, "y", "w", 14);

    mazerunner_add_edge(p_graph, "w", "z", 9);
    mazerunner_add_edge(p_graph, "z", "w", 9);

    mazerunner_add_edge(p_graph, "x", "y", 1);
    mazerunner_add_edge(p_graph, "y", "x", 1);

    mazerunner_add_edge(p_graph, "y", "z", 3);
    mazerunner_add_edge(p_graph, "z", "y", 3);

    /* Work */

    size_t       count       = 0;
    const char **p_neighbors = mazerunner_get_neighbors(p_graph, "A", &count);

    if (4 != count)
    {
        printf("count: %zu\n", count);
        TEST_FAIL();
    }

    free(p_neighbors);

    printf("\nTesting dijkstras search:\n");
    clock_t           begin     = clock();
    search_results_t *p_results = mazerunner_dijkstras_search(p_graph, "A", "I");
    clock_t           end       = clock();
    double            calc_time = (double)(end - begin) / CLOCKS_PER_SEC;

    printf("Time to calculate: %f ms\n", calc_time * 1000.0);

    if (NULL != p_results)
    {
        printf("weight: %zu, node_count: %zu\n", p_results->weight, p_results->node_count);
        printf("path: ");
        for (size_t index = 0; index < p_results->node_count; index++)
        {
            printf("%s -> ", p_results->pp_nodes[index]);
        }
    }
    printf("\n");

    mazerunner_free_results(&p_results);

    printf("\nTesting a* search:\n");
    begin     = clock();
    p_results = mazerunner_a_star_search(p_graph, "A", "I", heuristic_test);
    end       = clock();
    calc_time = (double)(end - begin) / CLOCKS_PER_SEC;

    printf("Time to calculate: %f ms\n", calc_time * 1000.0);

    if (NULL != p_results)
    {
        printf("weight: %zu, node_count: %zu\n", p_results->weight, p_results->node_count);
        printf("path: ");
        for (size_t index = 0; index < p_results->node_count; index++)
        {
            printf("%s -> ", p_results->pp_nodes[index]);
        }
    }
    else
    {
        printf("a* failed\n");
    }

    mazerunner_free_results(&p_results);

    printf("\n\n");

    // Delete them
    mazerunner_remove_vertex(p_graph, "j");
    mazerunner_remove_vertex(p_graph, "k");
    mazerunner_remove_vertex(p_graph, "l");
    mazerunner_remove_vertex(p_graph, "m");
    mazerunner_remove_vertex(p_graph, "n");
    mazerunner_remove_vertex(p_graph, "o");
    mazerunner_remove_vertex(p_graph, "p");
    mazerunner_remove_vertex(p_graph, "q");
    mazerunner_remove_vertex(p_graph, "r");
    mazerunner_remove_vertex(p_graph, "s");
    mazerunner_remove_vertex(p_graph, "t");
    mazerunner_remove_vertex(p_graph, "u");
    mazerunner_remove_vertex(p_graph, "v");
    mazerunner_remove_vertex(p_graph, "w");
    mazerunner_remove_vertex(p_graph, "x");
    mazerunner_remove_vertex(p_graph, "y");
    mazerunner_remove_vertex(p_graph, "z");

    printf("\nPrint all paths from node a\n");
    mazerunner_dijkstras_print_all(p_graph, "A");

    mazerunner_destroy_graph(&p_graph);
}
