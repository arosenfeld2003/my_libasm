#include "../libasm.h"
#include <stdio.h>
#include <string.h>

#define SIGN(x) ((x) > 0 ? 1 : ((x) < 0 ? -1 : 0))

#define ASSERT_STRCMP(s1, s2, test_name) \
    do { \
        int expected = strcmp(s1, s2); \
        int actual = my_strcmp(s1, s2); \
        if (SIGN(expected) != SIGN(actual)) { \
            printf("  FAIL %s: expected %d, got %d\n", test_name, expected, actual); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

int test_strcmp(void)
{
    // Test 1: Equal strings
    ASSERT_STRCMP("hello", "hello", "Equal strings");

    // Test 2: Empty strings
    ASSERT_STRCMP("", "", "Both empty strings");

    // Test 3: First string less than second
    ASSERT_STRCMP("abc", "abd", "First < second (last char)");

    // Test 4: First string greater than second
    ASSERT_STRCMP("abd", "abc", "First > second (last char)");

    // Test 5: First string is prefix of second
    ASSERT_STRCMP("hello", "hello world", "First is prefix of second");

    // Test 6: Second string is prefix of first
    ASSERT_STRCMP("hello world", "hello", "Second is prefix of first");

    // Test 7: First character differs
    ASSERT_STRCMP("abc", "bbc", "First character differs (<)");
    ASSERT_STRCMP("bbc", "abc", "First character differs (>)");

    // Test 8: One empty, one not
    ASSERT_STRCMP("", "hello", "Empty vs non-empty");
    ASSERT_STRCMP("hello", "", "Non-empty vs empty");

    // Test 9: Different lengths, same prefix
    ASSERT_STRCMP("test", "testing", "Shorter vs longer (same prefix)");
    ASSERT_STRCMP("testing", "test", "Longer vs shorter (same prefix)");

    // Test 10: Case sensitive
    ASSERT_STRCMP("Hello", "hello", "Case sensitive (H vs h)");
    ASSERT_STRCMP("hello", "Hello", "Case sensitive (h vs H)");

    // Test 11: Numbers as strings
    ASSERT_STRCMP("123", "123", "Equal numbers");
    ASSERT_STRCMP("123", "124", "Different numbers (<)");
    ASSERT_STRCMP("124", "123", "Different numbers (>)");

    // Test 12: Special characters
    ASSERT_STRCMP("test!", "test?", "Special characters (! vs ?)");

    return 0;
}
