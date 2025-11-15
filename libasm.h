#ifndef LIBASM_H
#define LIBASM_H

#include <stddef.h>
#include <sys/types.h>

/*
 * String manipulation functions
 */

// Calculate the length of a string
size_t my_strlen(const char *s);

// Locate character in string
char *my_strchr(const char *s, int c);

// Compare two strings
int my_strcmp(const char *s1, const char *s2);

// Compare two strings up to n characters
int my_strncmp(const char *s1, const char *s2, size_t n);

// Compare two strings ignoring case
int my_strcasecmp(const char *s1, const char *s2);

// Locate character in string (same as strchr)
char *my_index(const char *s, int c);

/*
 * Memory manipulation functions
 */

// Fill memory with a constant byte
void *my_memset(void *s, int c, size_t n);

// Copy memory area
void *my_memcpy(void *dest, const void *src, size_t n);

// Copy memory area (handles overlapping regions)
void *my_memmove(void *dest, const void *src, size_t n);

/*
 * I/O functions
 */

// Read from a file descriptor
ssize_t my_read(int fd, void *buf, size_t count);

// Write to a file descriptor
ssize_t my_write(int fd, const void *buf, size_t count);

#endif /* LIBASM_H */
