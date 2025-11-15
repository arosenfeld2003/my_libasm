#include "../libasm.h"
#include <stdio.h>
#include <string.h>

#define SIGN(x) ((x) > 0 ? 1 : ((x) < 0 ? -1 : 0))

#define ASSERT_STRNCMP(s1, s2, n, test_name) \
    do { \
        int expected = strncmp(s1, s2, n); \
        int actual = my_strncmp(s1, s2, n); \
        if (SIGN(expected) != SIGN(actual)) { \
            printf("  FAIL %s: expected %d, got %d\n", test_name, expected, actual); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

int test_strncmp(void)
{
    // Test 1: Equal strings, compare all
    ASSERT_STRNCMP("hello", "hello", 5, "Equal strings (n=5)");

    // Test 2: Equal strings, compare partial
    ASSERT_STRNCMP("hello", "hello", 3, "Equal strings (n=3)");

    // Test 3: Different strings, but equal within n
    ASSERT_STRNCMP("hello", "help", 3, "Different strings, equal within n");

    // Test 4: Different strings within n
    ASSERT_STRNCMP("hello", "help", 4, "Different at position 3");

    // Test 5: n = 0 (should always return 0)
    ASSERT_STRNCMP("abc", "xyz", 0, "Compare 0 characters");

    // Test 6: n = 1
    ASSERT_STRNCMP("abc", "bbc", 1, "Compare 1 character (different)");
    ASSERT_STRNCMP("abc", "abc", 1, "Compare 1 character (same)");

    // Test 7: First string less than second
    ASSERT_STRNCMP("abc", "abd", 3, "First < second");

    // Test 8: First string greater than second
    ASSERT_STRNCMP("abd", "abc", 3, "First > second");

    // Test 9: Different lengths, n extends past shorter
    ASSERT_STRNCMP("hello", "hello world", 5, "n = length of shorter");
    ASSERT_STRNCMP("hello", "hello world", 10, "n > length of shorter");

    // Test 10: Empty strings
    ASSERT_STRNCMP("", "", 5, "Both empty");
    ASSERT_STRNCMP("", "hello", 3, "First empty");
    ASSERT_STRNCMP("hello", "", 3, "Second empty");

    // Test 11: n larger than both strings
    ASSERT_STRNCMP("test", "test", 100, "n > both string lengths (equal)");
    ASSERT_STRNCMP("test", "text", 100, "n > both string lengths (different)");

    // Test 12: Case sensitivity
    ASSERT_STRNCMP("Hello", "hello", 5, "Case sensitive");
    ASSERT_STRNCMP("Hello", "hello", 1, "Case sensitive (first char)");

    // Test 13: Difference after n characters (should be equal)
    ASSERT_STRNCMP("testing123", "testing456", 7, "Equal within n, different after");

    // Test 14: Numbers
    ASSERT_STRNCMP("12345", "12345", 5, "Equal numbers");
    ASSERT_STRNCMP("12345", "12355", 3, "Numbers equal within n");
    ASSERT_STRNCMP("12345", "12355", 4, "Numbers different within n");

    return 0;
}
