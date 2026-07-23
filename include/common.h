/**
 * @file common.h
 *
 * @author Chase Carter
 *
 * @brief Common utilities for use across mutiple .c files.
 */

#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

#ifdef NDEBUG
#define EPRINTF(fmt, ...) ((void)0)
#else
#define EPRINTF(fmt, ...) \
    fprintf(stderr, "[DEBUG] %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#endif

typedef struct coord
{
    uint32_t x;
    uint32_t y;
} coord_t;

#endif // COMMON_H

/* End of file common.h */
