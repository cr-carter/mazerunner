/**
 * @file filereader.h
 *
 * @author Chase Carter
 *
 * @brief Reads a .txt file and gets a valid maze for use with the mazerunner.h functions
 */

#include <stdint.h>
#include <stdio.h>

typedef struct file_data
{
    uint32_t num_lines;
    uint32_t capacity;
    char   **pp_lines;
} file_data_t;

file_data_t *filereader_get_file_data(int argc, char *argv[]);

/* End of file filereader.h */
