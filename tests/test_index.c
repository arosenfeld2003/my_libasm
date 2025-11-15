#include "../libasm.h"
#include <stdio.h>
#include <strings.h>

#define ASSERT_EQUAL(expected, actual, test_name) \
    do { \
        if ((expected) != (actual)) { \
            printf("  FAIL %s: expected %p, got %p\n", test_name, (void*)(expected), (void*)(actual)); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

int test_index(void)
{
    char *expected, *actual;
    const char *str;

    // Test 1: Character found at beginning
    str = "Hello";
    expected = index(str, 'H');
    actual = my_index(str, 'H');
    ASSERT_EQUAL(expected, actual, "Character at beginning");

    // Test 2: Character found in middle
    str = "Hello";
    expected = index(str, 'e');
    actual = my_index(str, 'e');
    ASSERT_EQUAL(expected, actual, "Character in middle");

    // Test 3: Character found at end
    str = "Hello";
    expected = index(str, 'o');
    actual = my_index(str, 'o');
    ASSERT_EQUAL(expected, actual, "Character at end");

    // Test 4: Character not found
    str = "Hello";
    expected = index(str, 'z');
    actual = my_index(str, 'z');
    ASSERT_EQUAL(expected, actual, "Character not found");

    // Test 5: Null terminator
    str = "Hello";
    expected = index(str, '\0');
    actual = my_index(str, '\0');
    ASSERT_EQUAL(expected, actual, "Null terminator");

    // Test 6: Empty string
    str = "";
    expected = index(str, 'a');
    actual = my_index(str, 'a');
    ASSERT_EQUAL(expected, actual, "Empty string");

    // Test 7: Empty string with null terminator
    str = "";
    expected = index(str, '\0');
    actual = my_index(str, '\0');
    ASSERT_EQUAL(expected, actual, "Empty string null terminator");

    // Test 8: Multiple occurrences (should return first)
    str = "Hello World";
    expected = index(str, 'o');
    actual = my_index(str, 'o');
    ASSERT_EQUAL(expected, actual, "Multiple occurrences (first)");

    return 0;
}
