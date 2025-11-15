#include "../libasm.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

#define ASSERT_EQUAL(expected, actual, test_name) \
    do { \
        if ((expected) != (actual)) { \
            printf("  FAIL %s: expected %zd, got %zd\n", test_name, (ssize_t)(expected), (ssize_t)(actual)); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

#define ASSERT_STR_EQUAL(expected, actual, test_name) \
    do { \
        if (strcmp(expected, actual) != 0) { \
            printf("  FAIL %s: expected \"%s\", got \"%s\"\n", test_name, expected, actual); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

int test_read(void)
{
    ssize_t actual;
    int fd;
    char buf1[100];

    // Test 1: Read from file
    fd = open("/tmp/test_read1.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, "Hello, World!", 13);
    close(fd);

    fd = open("/tmp/test_read1.txt", O_RDONLY);
    memset(buf1, 0, sizeof(buf1));
    actual = my_read(fd, buf1, 13);
    close(fd);
    ASSERT_EQUAL(13, actual, "Read from file");
    ASSERT_STR_EQUAL("Hello, World!", buf1, "Read content matches");

    // Test 2: Read partial content
    fd = open("/tmp/test_read2.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, "0123456789", 10);
    close(fd);

    fd = open("/tmp/test_read2.txt", O_RDONLY);
    memset(buf1, 0, sizeof(buf1));
    actual = my_read(fd, buf1, 5);  // Read only 5 bytes
    close(fd);
    ASSERT_EQUAL(5, actual, "Read partial content");
    buf1[5] = '\0';  // Null terminate for comparison
    ASSERT_STR_EQUAL("01234", buf1, "Partial content matches");

    // Test 3: Read 0 bytes
    fd = open("/tmp/test_read3.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, "Test", 4);
    close(fd);

    fd = open("/tmp/test_read3.txt", O_RDONLY);
    memset(buf1, 'X', sizeof(buf1));
    actual = my_read(fd, buf1, 0);
    close(fd);
    ASSERT_EQUAL(0, actual, "Read 0 bytes");
    ASSERT_EQUAL('X', buf1[0], "Buffer unchanged after 0 byte read");

    // Test 4: Read until EOF
    fd = open("/tmp/test_read4.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, "Short", 5);
    close(fd);

    fd = open("/tmp/test_read4.txt", O_RDONLY);
    memset(buf1, 0, sizeof(buf1));
    actual = my_read(fd, buf1, 100);  // Try to read more than file contains
    close(fd);
    ASSERT_EQUAL(5, actual, "Read until EOF");
    ASSERT_STR_EQUAL("Short", buf1, "EOF content matches");

    // Test 5: Multiple reads
    fd = open("/tmp/test_read5.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, "ABCDEFGHIJ", 10);
    close(fd);

    fd = open("/tmp/test_read5.txt", O_RDONLY);
    memset(buf1, 0, sizeof(buf1));
    actual = my_read(fd, buf1, 3);
    ASSERT_EQUAL(3, actual, "First read");
    actual = my_read(fd, buf1 + 3, 3);
    ASSERT_EQUAL(3, actual, "Second read");
    close(fd);
    buf1[6] = '\0';
    ASSERT_STR_EQUAL("ABCDEF", buf1, "Multiple reads content");

    // Test 6: Read from invalid fd (should return -1)
    actual = my_read(-1, buf1, 10);
    ASSERT_EQUAL(-1, actual, "Read from invalid fd");

    // Clean up test files
    unlink("/tmp/test_read1.txt");
    unlink("/tmp/test_read2.txt");
    unlink("/tmp/test_read3.txt");
    unlink("/tmp/test_read4.txt");
    unlink("/tmp/test_read5.txt");

    return 0;
}
