#include "../libasm.h"
#include <stdio.h>
#include <string.h>

#define ASSERT_EQUAL(expected, actual, test_name) \
    do { \
        if ((expected) != (actual)) { \
            printf("  FAIL %s: expected %p, got %p\n", test_name, (void*)(expected), (void*)(actual)); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

int test_strchr(void)
{
    char *expected, *actual;
    const char *str;

    // Test 1: Character found at beginning
    str = "Hello";
    expected = strchr(str, 'H');
    actual = my_strchr(str, 'H');
    ASSERT_EQUAL(expected, actual, "Character at beginning");

    // Test 2: Character found in middle
    str = "Hello";
    expected = strchr(str, 'e');
    actual = my_strchr(str, 'e');
    ASSERT_EQUAL(expected, actual, "Character in middle");

    // Test 3: Character found at end
    str = "Hello";
    expected = strchr(str, 'o');
    actual = my_strchr(str, 'o');
    ASSERT_EQUAL(expected, actual, "Character at end");

    // Test 4: Character not found
    str = "Hello";
    expected = strchr(str, 'z');
    actual = my_strchr(str, 'z');
    ASSERT_EQUAL(expected, actual, "Character not found");

    // Test 5: Null terminator
    str = "Hello";
    expected = strchr(str, '\0');
    actual = my_strchr(str, '\0');
    ASSERT_EQUAL(expected, actual, "Null terminator");

    // Test 6: Empty string
    str = "";
    expected = strchr(str, 'a');
    actual = my_strchr(str, 'a');
    ASSERT_EQUAL(expected, actual, "Empty string");

    // Test 7: Empty string with null terminator
    str = "";
    expected = strchr(str, '\0');
    actual = my_strchr(str, '\0');
    ASSERT_EQUAL(expected, actual, "Empty string null terminator");

    // Test 8: Multiple occurrences (should return first)
    str = "Hello World";
    expected = strchr(str, 'o');
    actual = my_strchr(str, 'o');
    ASSERT_EQUAL(expected, actual, "Multiple occurrences (first)");

    return 0;
}
