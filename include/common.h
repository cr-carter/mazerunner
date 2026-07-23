/**
 * @file common.h
 *
 * @author Chase Carter
 *
 * @brief Common utilities for use across mutiple .c files.
 */

#ifdef NDEBUG
#define EPRINTF(fmt, ...) ((void)0)
#else
#define EPRINTF(fmt, ...) \
    fprintf(stderr, "[DEBUG] %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#endif

/* End of file common.h */
