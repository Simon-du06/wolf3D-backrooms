/*
** EPITECH PROJECT, 2025
** Platform compatibility
** File description:
** Cross-platform compatibility for Windows/Linux
*/

#ifndef PLATFORM_COMPAT_H
    #define PLATFORM_COMPAT_H

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #ifndef M_PI
        #define M_PI 3.14159265358979323846
    #endif

    #ifdef _WIN32
        #include <sys/types.h>

        #define strtok_r(str, delim, saveptr) strtok_s((str), (delim), (saveptr))
        #define __strtok_r(str, delim, saveptr) strtok_s((str), (delim), (saveptr))

static ssize_t getline(char **lineptr, size_t *n, FILE *stream)
{
    char *bufptr = NULL;
    char *p = NULL;
    char *new_buf = NULL;
    size_t size = 0;
    size_t offset = 0;
    int c = 0;

    if (lineptr == NULL || stream == NULL || n == NULL)
        return -1;
    bufptr = *lineptr;
    size = *n;
    c = fgetc(stream);
    if (c == EOF)
        return -1;
    if (bufptr == NULL) {
        size = 128;
        bufptr = malloc(size);
        if (bufptr == NULL)
            return -1;
    }
    p = bufptr;
    while (c != EOF) {
        offset = (size_t)(p - bufptr);
        if (offset + 1 >= size) {
            size += 128;
            new_buf = realloc(bufptr, size);
            if (new_buf == NULL)
                return -1;
            bufptr = new_buf;
            p = bufptr + offset;
        }
        *p++ = (char)c;
        if (c == '\n')
            break;
        c = fgetc(stream);
    }
    *p = '\0';
    *lineptr = bufptr;
    *n = size;
    return (ssize_t)(p - bufptr);
}

    #endif

#endif
