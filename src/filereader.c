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

file_data_t *
filereader_get_file_data (int argc, char *argv[])
{
    file_data_t *p_data   = NULL;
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
            p_data->num_lines = 0;
            p_data->capacity  = 10;
            p_data->pp_lines
                = calloc(p_data->capacity,
                         sizeof(*p_data->pp_lines)); // 10 is the initial value to store number
            // of lines. Arbitrary number.

            if (NULL == p_data->pp_lines)
            {
                free(p_data);
                p_data = NULL;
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

    uint32_t error = 0;

    if (NULL == p_buffer)
    {
        EPRINTF("%s", "Unable to allocate memory to read line in file");
        free(p_data->pp_lines);
        free(p_data);
        p_data = NULL;
        fclose(p_file);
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
            if (length + 1 >= size)
            {
                size         = size * 2;
                char *p_temp = realloc(p_buffer, size);

                if (NULL == p_temp)
                {
                    error = 1;
                    printf("%s", "Unable to allocate memory to read line in file");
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
        if (NULL != p_data)
        {
            if (NULL != p_data->pp_lines)
            {
                for (uint32_t index = 0; index < p_data->num_lines; index++)
                {
                    free(p_data->pp_lines[index]);
                }

                free(p_data->pp_lines);
            }
        }

        free(p_data);
        p_data = NULL;
    }

    free(p_buffer);

    if (NULL != p_file)
    {
        fclose(p_file);
    }

    return p_data;
}

/* End of file filereader.c */
