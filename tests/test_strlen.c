#include "../libasm.h"
#include <stdio.h>
#include <string.h>

#define ASSERT_EQUAL(expected, actual, test_name) \
    do { \
        if ((expected) != (actual)) { \
            printf("  FAIL %s: expected %zu, got %zu\n", test_name, (size_t)(expected), (size_t)(actual)); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

int test_strlen(void)
{
    size_t expected, actual;

    // Test 1: Empty string
    expected = strlen("");
    actual = my_strlen("");
    ASSERT_EQUAL(expected, actual, "Empty string");

    // Test 2: Single character
    expected = strlen("a");
    actual = my_strlen("a");
    ASSERT_EQUAL(expected, actual, "Single character");

    // Test 3: Normal string
    expected = strlen("Hello, World!");
    actual = my_strlen("Hello, World!");
    ASSERT_EQUAL(expected, actual, "Normal string");

    // Test 4: Long string
    const char *long_str = "This is a much longer string to test the strlen function with more characters";
    expected = strlen(long_str);
    actual = my_strlen(long_str);
    ASSERT_EQUAL(expected, actual, "Long string");

    // Test 5: String with numbers
    expected = strlen("12345678901234567890");
    actual = my_strlen("12345678901234567890");
    ASSERT_EQUAL(expected, actual, "String with numbers");

    // Test 6: String with special characters
    expected = strlen("!@#$%^&*()");
    actual = my_strlen("!@#$%^&*()");
    ASSERT_EQUAL(expected, actual, "Special characters");

    // Test 7: String with spaces
    expected = strlen("   spaces   ");
    actual = my_strlen("   spaces   ");
    ASSERT_EQUAL(expected, actual, "String with spaces");

    return 0;
}
