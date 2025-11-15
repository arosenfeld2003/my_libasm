#include "../libasm.h"
#include <stdio.h>
#include <strings.h>

#define SIGN(x) ((x) > 0 ? 1 : ((x) < 0 ? -1 : 0))

#define ASSERT_STRCASECMP(s1, s2, test_name) \
    do { \
        int expected = strcasecmp(s1, s2); \
        int actual = my_strcasecmp(s1, s2); \
        if (SIGN(expected) != SIGN(actual)) { \
            printf("  FAIL %s: expected %d, got %d\n", test_name, expected, actual); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

int test_strcasecmp(void)
{
    // Test 1: Equal strings (same case)
    ASSERT_STRCASECMP("hello", "hello", "Equal strings (same case)");

    // Test 2: Equal strings (different case)
    ASSERT_STRCASECMP("hello", "HELLO", "Equal strings (lower vs upper)");
    ASSERT_STRCASECMP("HELLO", "hello", "Equal strings (upper vs lower)");

    // Test 3: Mixed case
    ASSERT_STRCASECMP("HeLLo", "hEllO", "Equal strings (mixed case)");

    // Test 4: Empty strings
    ASSERT_STRCASECMP("", "", "Both empty");

    // Test 5: Different strings (case insensitive)
    ASSERT_STRCASECMP("abc", "ABD", "First < second (case insensitive)");
    ASSERT_STRCASECMP("ABD", "abc", "First > second (case insensitive)");

    // Test 6: One empty, one not
    ASSERT_STRCASECMP("", "HELLO", "Empty vs non-empty");
    ASSERT_STRCASECMP("HELLO", "", "Non-empty vs empty");

    // Test 7: Prefix (case insensitive)
    ASSERT_STRCASECMP("hello", "HELLO WORLD", "First is prefix (case insensitive)");
    ASSERT_STRCASECMP("HELLO WORLD", "hello", "Second is prefix (case insensitive)");

    // Test 8: Numbers (case doesn't matter)
    ASSERT_STRCASECMP("123", "123", "Equal numbers");

    // Test 9: Mixed alphanumeric
    ASSERT_STRCASECMP("Test123", "TEST123", "Alphanumeric (case insensitive)");
    ASSERT_STRCASECMP("test123", "TEST456", "Alphanumeric different");

    // Test 10: Special characters
    ASSERT_STRCASECMP("Hello!", "HELLO!", "With special characters");

    // Test 11: Only case differs
    ASSERT_STRCASECMP("ABC", "abc", "Only case differs (should be equal)");
    ASSERT_STRCASECMP("AbCdEf", "aBcDeF", "Mixed case equal");

    // Test 12: Different at first character (case insensitive)
    ASSERT_STRCASECMP("abc", "BBC", "First char different (<)");
    ASSERT_STRCASECMP("BBC", "abc", "First char different (>)");

    // Test 13: Longer strings
    ASSERT_STRCASECMP("The Quick Brown Fox", "THE QUICK BROWN FOX", "Long string equal");
    ASSERT_STRCASECMP("The Quick Brown Fox", "THE QUICK BROWN CAT", "Long string different");

    return 0;
}
