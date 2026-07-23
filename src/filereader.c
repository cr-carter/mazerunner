/**
 * @file filereader.c
 *
 * @author Chase Carter
 *
 * @brief Reads a .txt file and gets a valid maze for use with the mazerunner.h functions
 */

#include "filereader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"

typedef struct path path_t;

struct path
{
    uint32_t weight;  // Total weight of path at current point
    uint8_t  visited; // If path has been visited

    coord_t p_current;  // Corresponding coordinates
    path_t *p_previous; // Previous point taken to get to current point
};

static const int x_check[4] = { 1, -1, 0, 0 };
static const int y_check[4] = { 0, 0, 1, -1 };

/* Static Functions */
uint32_t          _heuristic(const void *current_data, const void *goal_data);
search_results_t *_get_dijkstras_results(path_t *p_answer, maze_data_t *p_data);

/* Public Functions */

maze_data_t *
filereader_get_maze_data (int argc, char *argv[])
{
    maze_data_t *p_data   = NULL;
    FILE        *p_file   = NULL;
    char        *p_buffer = NULL;

    do
    {
        if ((2 != argc) || (NULL == argv) || (NULL == argv[1]))
        {
            EPRINTF("%s",
                    "Invalid program arguments. Only one cli argument allowed, must be a "
                    "valid file.");
            break;
        }

        p_file = fopen(argv[1], "r");

        if (NULL == p_file)
        {
            EPRINTF("%s%s", "Unable to open file ", argv[1]);
            break;
        }

    } while (0);

    if (NULL != p_file)
    {
        p_data = calloc(1, sizeof(*p_data));
        if (NULL != p_data)
        {
            p_data->start     = (coord_t) { .x = 0, .y = 0 };
            p_data->end       = (coord_t) { .x = 0, .y = 0 };
            p_data->num_lines = 0;
            p_data->capacity  = 10;
            p_data->pp_lines
                = calloc(p_data->capacity,
                         sizeof(*p_data->pp_lines)); // 10 is the initial value to store number
            // of lines. Arbitrary number.

            if (NULL == p_data->pp_lines)
            {
                filereader_delete_maze_data(&p_data);
            }
        }
    }

    uint32_t size = 128; // 128 is the initial value for buffer length to read lines from file.
                         // Arbitrary number.
    uint32_t length = 0;

    if (NULL == p_data)
    {
        EPRINTF("%s", "Unable to allocate memory to store file data");
    }
    else
    {
        p_buffer = calloc(size, sizeof(*p_buffer));
    }

    uint8_t error = 0;

    if (NULL == p_buffer)
    {
        EPRINTF("%s", "Unable to allocate memory to read line in file");
        filereader_delete_maze_data(&p_data);
        error = 1;
    }

    int32_t next_ch = 0;

    while ((0 == error) && ((next_ch = fgetc(p_file)) != EOF))
    {
        // '>', '@', ' ', '#', '\n' are the only valid characters for the maze
        if ((next_ch != '>') && (next_ch != '@') && (next_ch != ' ') && (next_ch != '#')
            && (next_ch != '\n'))
        {
            error = 1;
            break;
        }

        if (next_ch != '\n')
        {
            if (next_ch == '>') // start
            {
                if (p_data->start.x != 0)
                {
                    error = 1;
                    break;
                }
                p_data->start = (coord_t) { .x = length, .y = p_data->num_lines };
            }

            if (next_ch == '@') // end
            {
                if (p_data->end.x != 0)
                {
                    error = 1;
                    break;
                }
                p_data->end = (coord_t) { .x = length, .y = p_data->num_lines };
            }

            if (length + 1 >= size)
            {
                size         = size * 2;
                char *p_temp = realloc(p_buffer, size);

                if (NULL == p_temp)
                {
                    error = 1;
                    EPRINTF("%s", "Unable to allocate memory to read line in file");
                    break;
                }

                p_buffer = p_temp;
            }

            printf("%c", (char)next_ch);
            p_buffer[length++] = (char)next_ch;
        }
        else
        {
            if (p_data->num_lines >= p_data->capacity)
            {
                p_data->capacity = p_data->capacity * 2;
                char **pp_temp
                    = realloc(p_data->pp_lines, p_data->capacity * sizeof(*p_data->pp_lines));

                if (NULL == pp_temp)
                {
                    EPRINTF("%s", "Unable to allocate memory to read line in file");
                    error = 1;
                    break;
                }

                p_data->pp_lines = pp_temp;
            }

            p_buffer[length]                    = '\0';
            p_data->pp_lines[p_data->num_lines] = calloc(length + 1, sizeof(*p_data->pp_lines[0]));

            if (NULL == p_data->pp_lines[p_data->num_lines])
            {
                EPRINTF("%s", "Unable to allocate memory to read line in file");
                error = 1;
                break;
            }

            memcpy(p_data->pp_lines[p_data->num_lines], p_buffer, length + 1);

            p_data->num_lines += 1;
            length = 0;
            printf("\n");
        }
    }
    printf("\n");

    while ((0 == error) && (length > 0))
    {
        if (p_data->num_lines >= p_data->capacity)
        {
            p_data->capacity = p_data->capacity * 2;
            char **pp_temp
                = realloc(p_data->pp_lines, p_data->capacity * sizeof(*p_data->pp_lines));

            if (NULL == pp_temp)
            {
                EPRINTF("%s", "Unable to allocate memory to read line in file");
                error = 1;
                break;
            }

            p_data->pp_lines = pp_temp;
        }

        p_buffer[length]                    = '\0';
        p_data->pp_lines[p_data->num_lines] = calloc(length + 1, sizeof(*p_data->pp_lines[0]));

        if (NULL == p_data->pp_lines[p_data->num_lines])
        {
            error = 1;
            break;
        }

        memcpy(p_data->pp_lines[p_data->num_lines], p_buffer, length + 1);

        p_data->num_lines += 1;
        length = 0;
        printf("\n");
    };

    if (1 == error) // Cleanup if error occurred
    {
        filereader_delete_maze_data(&p_data);
    }

    free(p_buffer);

    if (NULL != p_file)
    {
        fclose(p_file);
    }

    return p_data;
}

int32_t
filereader_delete_maze_data (maze_data_t **p_data)
{
    int32_t retval = EXIT_SUCCESS;

    if ((NULL == p_data) || (NULL == *p_data))
    {
        retval = EXIT_FAILURE;
    }

    if (EXIT_SUCCESS == retval)
    {
        if (NULL != (*p_data)->pp_lines)
        {
            for (uint32_t index = 0; index < (*p_data)->num_lines; index++)
            {
                free((*p_data)->pp_lines[index]);
                (*p_data)->pp_lines[index] = NULL;
            }
            free((*p_data)->pp_lines);
            (*p_data)->pp_lines = NULL;
        }
        free(*p_data);
        *p_data = NULL;
    }

    return retval;
}

search_results_t *
filereader_djikstras_search (maze_data_t *p_data)
{
    search_results_t *p_results = NULL;

    coord_t start = (coord_t) { .x = 0, .y = 0 };
    coord_t end   = (coord_t) { .x = 0, .y = 0 };

    path_t **p_paths = NULL;
    uint8_t  error   = 0;

    if (NULL != p_data)
    {
        start = p_data->start;
        end   = p_data->end;
    }

    if ((0 != start.x) && (0 != start.y) && (0 != end.x) && (0 != end.y))
    {
        p_paths = calloc(p_data->num_lines, sizeof(*p_paths));
    }

    if (NULL != p_paths)
    {
        for (uint32_t y_coord = 0; y_coord < p_data->num_lines; y_coord++)
        {
            uint64_t width   = strlen(p_data->pp_lines[y_coord]);
            p_paths[y_coord] = calloc(width, sizeof(*p_paths[y_coord]));

            if (NULL == p_paths[y_coord])
            {
                error = 1;
                break;
            }

            for (uint32_t x_coord = 0; x_coord < width; x_coord++)
            {
                p_paths[y_coord][x_coord].weight     = UINT32_MAX;
                p_paths[y_coord][x_coord].visited    = 0;
                p_paths[y_coord][x_coord].p_current  = (coord_t) { x_coord, y_coord };
                p_paths[y_coord][x_coord].p_previous = NULL;
            }
        }
    }

    if (0 == error)
    {
        p_paths[start.y][start.x].weight = 0;
    }

    while (0 == error)
    {
        path_t *p_current = NULL;

        for (uint32_t y_coord = 0; y_coord < p_data->num_lines; y_coord++)
        {
            uint64_t width = strlen(p_data->pp_lines[y_coord]);

            for (uint32_t x_coord = 0; x_coord < width; x_coord++)
            {
                if ('#' == p_data->pp_lines[y_coord][x_coord])
                {
                    continue;
                }

                path_t *p_check = &p_paths[y_coord][x_coord];

                if ((1 == p_check->visited) || (UINT32_MAX == p_check->weight))
                {
                    continue;
                }

                if ((NULL == p_current) || (p_check->weight < p_current->weight))
                {
                    p_current = p_check;
                }
            }
        }

        if (NULL == p_current)
        {
            break;
        }

        p_current->visited = 1;

        for (uint8_t index = 0; index < 4; index++)
        {
            int32_t nx = (int32_t)p_current->p_current.x + x_check[index];
            int32_t ny = (int32_t)p_current->p_current.y + y_check[index];

            if ((ny < 0) || (ny >= (int32_t)p_data->num_lines))
            {
                continue;
            }

            size_t width = strlen(p_data->pp_lines[ny]);

            if ((nx < 0) || (nx >= (int32_t)width))
            {
                continue;
            }

            if ('#' == p_data->pp_lines[ny][nx])
            {
                continue;
            }

            path_t *p_neighbor = &p_paths[ny][nx];

            if (1 == p_neighbor->visited)
            {
                continue;
            }

            uint32_t new_weight = p_current->weight + 1;

            if (new_weight < p_neighbor->weight)
            {
                p_neighbor->weight     = new_weight;
                p_neighbor->p_previous = p_current;
            }
        }
    }

    if (UINT32_MAX == p_paths[end.y][end.x].weight)
    {
        free(p_paths);
        return NULL;
    }

    p_results = _get_dijkstras_results(&p_paths[end.y][end.x], p_data);

    if (NULL == p_results)
    {
        free(p_paths);
        return NULL;
    }

    for (uint32_t index = 0; index < p_data->num_lines; index++)
    {
        free(p_paths[index]);
    }

    free(p_paths);

    return p_results;
}

void
filereader_free_results (search_results_t **pp_results)
{
    free((*pp_results)->p_path);
    free(*pp_results);
    *pp_results = NULL;
}

/* Static Functions */
uint32_t
_heuristic (const void *current_data, const void *goal_data)
{
    if ((NULL == current_data) || (NULL == goal_data))
    {
        return 0;
    }
    const coord_t a = *(const coord_t *)current_data;
    const coord_t b = *(const coord_t *)goal_data;

    uint32_t dx = 0;
    uint32_t dy = 0;

    if (a.x > b.x)
    {
        dx = a.x - b.x;
    }
    else
    {
        dx = b.x - a.x;
    }

    if (a.y > b.y)
    {
        dy = a.y - b.y;
    }
    else
    {
        dy = b.y - a.y;
    }

    return (dx + dy);
}

/**
 * @brief Constructs a Dijkstra result structure from a terminal path node node
 * chain.
 *
 * @param[in] p_answer Pointer to the target destination path node.
 *
 * @return Dynamically allocated results structure, or NULL on failure.
 */
search_results_t *
_get_dijkstras_results (path_t *p_answer, maze_data_t *p_data)
{
    search_results_t *p_results = calloc(1, sizeof(*p_results));

    if (NULL == p_results)
    {
        return NULL;
    }

    p_results->weight = p_answer->weight;

    uint32_t node_count = 0;
    path_t  *p_current  = p_answer;

    for (path_t *p_temp = p_current; NULL != p_temp; p_temp = p_temp->p_previous)
    {
        uint32_t y_coord = p_temp->p_current.y;
        uint32_t x_coord = p_temp->p_current.x;
        if (' ' == p_data->pp_lines[y_coord][x_coord])
        {
            p_data->pp_lines[y_coord][x_coord] = '.';
        }
        node_count++;
    }

    if (0 == node_count)
    {
        free(p_results);
        return NULL;
    }

    p_results->p_path = calloc(node_count, sizeof(*p_results->p_path));

    if (NULL == p_results->p_path)
    {
        free(p_results);
        return NULL;
    }

    p_results->node_count = node_count;

    p_current = p_answer;

    for (uint32_t index = node_count; index > 0; index--)
    {
        p_results->p_path[index - 1] = p_current->p_current;
        p_current                    = p_current->p_previous;
    }

    return p_results;
}
/* End of file filereader.c */
