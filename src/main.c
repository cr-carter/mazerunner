/**
 * @file main.c
 *
 * @author Chase Carter
 *
 * @brief Entry point to program utilizing mazerunner.h functions.
 */

#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "filereader.h"

int
main (int argc, char *argv[])
{
    maze_data_t *p_data = filereader_get_maze_data(argc, argv);
    printf("start: %u, %u, end: %u, %u\n",
           p_data->start.x,
           p_data->start.y,
           p_data->end.x,
           p_data->end.y);

    search_results_t *p_results = filereader_djikstras_search(p_data);
    filereader_free_results(&p_results);
    for (uint32_t y_coord = 0; y_coord < p_data->num_lines; y_coord++)
    {
        uint32_t width = (uint32_t)strlen(p_data->pp_lines[y_coord]);
        for (uint32_t x_coord = 0; x_coord < width; x_coord++)
        {
            printf("%c", p_data->pp_lines[y_coord][x_coord]);
        }
        printf("\n");
    }
    printf("\n");

    filereader_delete_maze_data(&p_data);
    return EXIT_SUCCESS;
}

/* End of file main.c */
