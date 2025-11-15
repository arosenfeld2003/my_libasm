#include "../libasm.h"
#include <stdio.h>
#include <string.h>

#define ASSERT_MEMMOVE(buf_std, dest_std, ret_std, buf_my, dest_my, ret_my, size, test_name) \
    do { \
        if (memcmp(buf_std, buf_my, size) != 0) { \
            printf("  FAIL %s: memory contents differ\n", test_name); \
            return 1; \
        } else if (ret_std != dest_std) { \
            printf("  FAIL %s: standard return value incorrect (expected %p, got %p)\n", test_name, (void*)dest_std, (void*)ret_std); \
            return 1; \
        } else if (ret_my != dest_my) { \
            printf("  FAIL %s: return value incorrect (expected %p, got %p)\n", test_name, (void*)dest_my, (void*)ret_my); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

int test_memmove(void)
{
    char buf1[100], buf2[100];
    void *ret1, *ret2;

    // Test 1: Non-overlapping regions (like memcpy)
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    strcpy(buf1, "Hello, World!");
    strcpy(buf2, "Hello, World!");
    ret1 = memmove(buf1 + 20, buf1, 14);  // Include null terminator
    ret2 = my_memmove(buf2 + 20, buf2, 14);
    ASSERT_MEMMOVE(buf1, buf1 + 20, ret1, buf2, buf2 + 20, ret2, sizeof(buf1), "Non-overlapping copy");

    // Test 2: Overlapping - dest after src (forward copy)
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    strcpy(buf1, "0123456789");
    strcpy(buf2, "0123456789");
    ret1 = memmove(buf1 + 2, buf1, 8);
    ret2 = my_memmove(buf2 + 2, buf2, 8);
    ASSERT_MEMMOVE(buf1, buf1 + 2, ret1, buf2, buf2 + 2, ret2, sizeof(buf1), "Overlap: dest after src");

    // Test 3: Overlapping - dest before src (backward copy)
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    strcpy(buf1, "0123456789");
    strcpy(buf2, "0123456789");
    ret1 = memmove(buf1, buf1 + 2, 8);
    ret2 = my_memmove(buf2, buf2 + 2, 8);
    ASSERT_MEMMOVE(buf1, buf1, ret1, buf2, buf2, ret2, sizeof(buf1), "Overlap: dest before src");

    // Test 4: Same location (src == dest)
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    strcpy(buf1, "Test String");
    strcpy(buf2, "Test String");
    ret1 = memmove(buf1, buf1, 12);
    ret2 = my_memmove(buf2, buf2, 12);
    ASSERT_MEMMOVE(buf1, buf1, ret1, buf2, buf2, ret2, sizeof(buf1), "Same location (no-op)");

    // Test 5: Partial overlap (small)
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    strcpy(buf1, "ABCDEFGH");
    strcpy(buf2, "ABCDEFGH");
    ret1 = memmove(buf1 + 1, buf1, 5);
    ret2 = my_memmove(buf2 + 1, buf2, 5);
    ASSERT_MEMMOVE(buf1, buf1 + 1, ret1, buf2, buf2 + 1, ret2, sizeof(buf1), "Partial overlap (shift right)");

    // Test 6: Partial overlap (backward)
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    strcpy(buf1, "ABCDEFGH");
    strcpy(buf2, "ABCDEFGH");
    ret1 = memmove(buf1, buf1 + 1, 5);
    ret2 = my_memmove(buf2, buf2 + 1, 5);
    ASSERT_MEMMOVE(buf1, buf1, ret1, buf2, buf2, ret2, sizeof(buf1), "Partial overlap (shift left)");

    // Test 7: Large overlap
    memset(buf1, 'X', sizeof(buf1));
    memset(buf2, 'X', sizeof(buf2));
    strcpy(buf1, "The quick brown fox jumps over the lazy dog");
    strcpy(buf2, "The quick brown fox jumps over the lazy dog");
    ret1 = memmove(buf1 + 4, buf1, 40);
    ret2 = my_memmove(buf2 + 4, buf2, 40);
    ASSERT_MEMMOVE(buf1, buf1 + 4, ret1, buf2, buf2 + 4, ret2, sizeof(buf1), "Large overlap (forward)");

    // Test 8: Copy 1 byte
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    strcpy(buf1, "Test");
    strcpy(buf2, "Test");
    ret1 = memmove(buf1 + 1, buf1, 1);
    ret2 = my_memmove(buf2 + 1, buf2, 1);
    ASSERT_MEMMOVE(buf1, buf1 + 1, ret1, buf2, buf2 + 1, ret2, sizeof(buf1), "Single byte overlap");

    // Test 9: Binary data with nulls (overlapping)
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    buf1[0] = 'A'; buf1[1] = '\0'; buf1[2] = 'B'; buf1[3] = '\0'; buf1[4] = 'C';
    buf2[0] = 'A'; buf2[1] = '\0'; buf2[2] = 'B'; buf2[3] = '\0'; buf2[4] = 'C';
    ret1 = memmove(buf1 + 1, buf1, 4);
    ret2 = my_memmove(buf2 + 1, buf2, 4);
    ASSERT_MEMMOVE(buf1, buf1 + 1, ret1, buf2, buf2 + 1, ret2, sizeof(buf1), "Binary data overlap");

    return 0;
}
