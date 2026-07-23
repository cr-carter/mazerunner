# 170D Mod-M DSAII Lab 2

Write a program that reads a maze file and prints the maze with solution between start and finish.
Program will take exactly one argument, the file to use as a maze.

## Valid Maze Rules

- Allowed Characters
    - (`0x23`): `#` Wall
    - (`0x3e`): `>` Start
    - (`0x40`): `@` Destination
    - (`0x20`): ` ` Space for open area
    - (`0x10`): `\n` Not interpreted as a vertex
-   There shall be only one start point
-   There shall be only one end point
-   Maze shall be entirely surrounded by walls (Neither `>` or `@` should be able to explore beyond the edge)
-   Lines of file *may* not be the same length
-   Last line is not guaranteed to have a newline

## Input Format

The file represents a maze. Walls are `#` characters and empty space is the space character. `>` is the start point and `@` represents the destination.

Maze Example:

    $ cat maze01.txt
    ######################
    #  > ####   ##@     #
    #    ##     ####### ###
    ## #### #   ###      ##
     # #### #######  ### ##
     # ####          ### ##
     #      ######       ##
    #####################

Expected Output:

    $ ./maze maze01.txt
    ######################
    #  > ####   ##@.....#
    # .. ##     #######.###
    ##.#### #   ###..... ##
     #.#### #######. ### ##
     #.####......... ### ##
     #......######       ##
    #####################

### Execution

-   When run with a valid maze, the program should print a shortest path from start to finish on the maze using the `.` character to represent the traveled path.
-   If no route exists, the maze should be printed without modification and no other output, exiting with a success status.
-   Only spaces(` `) should be explored.
-   Only orthogonal moves are allowed (no diagonals).
-   Invalid files (unsupported character, not surrounded by walls, invalid number of start/end, etc) should print an informative message and exit with a failure status.