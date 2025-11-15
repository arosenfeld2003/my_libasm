#include "../libasm.h"
#include <stdio.h>
#include <string.h>

#define ASSERT_MEM_EQUAL(buf_std, ret_std, buf_my, ret_my, size, test_name) \
    do { \
        (void)ret_std; \
        if (memcmp(buf_std, buf_my, size) != 0) { \
            printf("  FAIL %s: memory contents differ\n", test_name); \
            return 1; \
        } else if (buf_my != ret_my) { \
            printf("  FAIL %s: return value incorrect (expected %p, got %p)\n", test_name, (void*)buf_my, (void*)ret_my); \
            return 1; \
        } else { \
            printf("  PASS %s\n", test_name); \
        } \
    } while(0)

int test_memset(void)
{
    char buf1[100], buf2[100];
    void *ret1, *ret2;

    // Test 1: Fill with zeros
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    ret1 = memset(buf1, 'A', 10);
    ret2 = my_memset(buf2, 'A', 10);
    ASSERT_MEM_EQUAL(buf1, ret1, buf2, ret2, sizeof(buf1), "Fill 10 bytes with 'A'");

    // Test 2: Fill with different character
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    ret1 = memset(buf1, 'Z', 50);
    ret2 = my_memset(buf2, 'Z', 50);
    ASSERT_MEM_EQUAL(buf1, ret1, buf2, ret2, sizeof(buf1), "Fill 50 bytes with 'Z'");

    // Test 3: Fill with zero
    memset(buf1, 'X', sizeof(buf1));
    memset(buf2, 'X', sizeof(buf2));
    ret1 = memset(buf1, 0, 30);
    ret2 = my_memset(buf2, 0, 30);
    ASSERT_MEM_EQUAL(buf1, ret1, buf2, ret2, sizeof(buf1), "Fill 30 bytes with zero");

    // Test 4: Fill single byte
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    ret1 = memset(buf1, 'B', 1);
    ret2 = my_memset(buf2, 'B', 1);
    ASSERT_MEM_EQUAL(buf1, ret1, buf2, ret2, sizeof(buf1), "Fill 1 byte");

    // Test 5: Fill entire buffer
    ret1 = memset(buf1, 'C', sizeof(buf1));
    ret2 = my_memset(buf2, 'C', sizeof(buf2));
    ASSERT_MEM_EQUAL(buf1, ret1, buf2, ret2, sizeof(buf1), "Fill entire buffer");

    // Test 6: Fill with byte value > 127
    memset(buf1, 0, sizeof(buf1));
    memset(buf2, 0, sizeof(buf2));
    ret1 = memset(buf1, 255, 20);
    ret2 = my_memset(buf2, 255, 20);
    ASSERT_MEM_EQUAL(buf1, ret1, buf2, ret2, sizeof(buf1), "Fill with 255");

    return 0;
}
