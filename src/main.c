/**
 * @file main.c
 *
 * @author Chase Carter
 *
 * @brief Entry point to program utilizing mazerunner.h functions.
 */

#include <stdlib.h>

#include "common.h"
#include "filereader.h"
#include "mazerunner.h"

int
main (int argc, char *argv[])
{
    filereader_get_file_data(argc, argv);
    return EXIT_SUCCESS;
}

/* End of file main.c */
