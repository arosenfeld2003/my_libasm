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

int test_write(void)
{
    ssize_t expected, actual;
    int fd;
    char buffer[100];

    // Test 1: Write to stdout (visual confirmation)
    printf("  [Visual test: should see 'Hello!' below]\n  ");
    actual = my_write(1, "Hello!\n", 7);
    ASSERT_EQUAL(7, actual, "Write to stdout");

    // Test 2: Write to file
    fd = open("/tmp/test_write.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        printf("  FAIL Failed to open test file\n");
        return 1;
    }
    expected = write(fd, "Test", 4);
    close(fd);

    fd = open("/tmp/test_write2.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    actual = my_write(fd, "Test", 4);
    close(fd);
    ASSERT_EQUAL(expected, actual, "Write to file");

    // Test 3: Write empty string (0 bytes)
    fd = open("/tmp/test_write3.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    expected = write(fd, "", 0);
    close(fd);

    fd = open("/tmp/test_write4.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    actual = my_write(fd, "", 0);
    close(fd);
    ASSERT_EQUAL(expected, actual, "Write 0 bytes");

    // Test 4: Write longer content
    strcpy(buffer, "The quick brown fox jumps over the lazy dog");
    fd = open("/tmp/test_write5.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    expected = write(fd, buffer, strlen(buffer));
    close(fd);

    fd = open("/tmp/test_write6.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    actual = my_write(fd, buffer, strlen(buffer));
    close(fd);
    ASSERT_EQUAL(expected, actual, "Write long string");

    // Test 5: Write single byte
    fd = open("/tmp/test_write7.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    expected = write(fd, "X", 1);
    close(fd);

    fd = open("/tmp/test_write8.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    actual = my_write(fd, "X", 1);
    close(fd);
    ASSERT_EQUAL(expected, actual, "Write single byte");

    // Test 6: Write to invalid fd (should return -1)
    expected = write(-1, "test", 4);
    actual = my_write(-1, "test", 4);
    ASSERT_EQUAL(expected, actual, "Write to invalid fd");

    // Clean up test files
    unlink("/tmp/test_write.txt");
    unlink("/tmp/test_write2.txt");
    unlink("/tmp/test_write3.txt");
    unlink("/tmp/test_write4.txt");
    unlink("/tmp/test_write5.txt");
    unlink("/tmp/test_write6.txt");
    unlink("/tmp/test_write7.txt");
    unlink("/tmp/test_write8.txt");

    return 0;
}
