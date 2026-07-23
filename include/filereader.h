/**
 * @file filereader.h
 *
 * @author Chase Carter
 *
 * @brief Reads a .txt file and gets a valid maze for use with the mazerunner.h functions
 */

#include <stdint.h>
#include <stdio.h>

#include "common.h"

/**
 * @brief Structure to store pathfinding result data.
 */
typedef struct search_results
{
    uint32_t weight;     /**< Total cost/weight of the calculated path. */
    uint32_t node_count; /**< Total number of nodes in the calculated path. */
    coord_t *p_path;     /**< Array of coordinates in traversal order. */
} search_results_t;

typedef struct maze_data
{
    uint32_t num_lines;
    uint32_t capacity;
    coord_t  start;
    coord_t  end;
    char   **pp_lines;
} maze_data_t;

maze_data_t *filereader_get_maze_data(int argc, char *argv[]);

int32_t filereader_delete_maze_data(maze_data_t **p_data);

search_results_t *filereader_djikstras_search(maze_data_t *p_data);

void filereader_free_results(search_results_t **pp_results);

/* End of file filereader.h */
