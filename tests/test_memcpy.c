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

int test_memcpy(void)
{
    char src[100], dst1[100], dst2[100];
    void *ret1, *ret2;

    // Test 1: Copy simple string
    strcpy(src, "Hello, World!");
    memset(dst1, 0, sizeof(dst1));
    memset(dst2, 0, sizeof(dst2));
    ret1 = memcpy(dst1, src, strlen(src) + 1);
    ret2 = my_memcpy(dst2, src, strlen(src) + 1);
    ASSERT_MEM_EQUAL(dst1, ret1, dst2, ret2, sizeof(dst1), "Copy simple string");

    // Test 2: Copy 10 bytes
    memset(src, 'A', sizeof(src));
    memset(dst1, 0, sizeof(dst1));
    memset(dst2, 0, sizeof(dst2));
    ret1 = memcpy(dst1, src, 10);
    ret2 = my_memcpy(dst2, src, 10);
    ASSERT_MEM_EQUAL(dst1, ret1, dst2, ret2, sizeof(dst1), "Copy 10 bytes");

    // Test 3: Copy 1 byte
    memset(src, 'X', sizeof(src));
    memset(dst1, 0, sizeof(dst1));
    memset(dst2, 0, sizeof(dst2));
    ret1 = memcpy(dst1, src, 1);
    ret2 = my_memcpy(dst2, src, 1);
    ASSERT_MEM_EQUAL(dst1, ret1, dst2, ret2, sizeof(dst1), "Copy 1 byte");

    // Test 4: Copy entire buffer
    memset(src, 'Z', sizeof(src));
    memset(dst1, 0, sizeof(dst1));
    memset(dst2, 0, sizeof(dst2));
    ret1 = memcpy(dst1, src, sizeof(src));
    ret2 = my_memcpy(dst2, src, sizeof(src));
    ASSERT_MEM_EQUAL(dst1, ret1, dst2, ret2, sizeof(dst1), "Copy entire buffer");

    // Test 5: Copy binary data (with null bytes)
    src[0] = 'A';
    src[1] = '\0';
    src[2] = 'B';
    src[3] = '\0';
    src[4] = 'C';
    memset(dst1, 0, sizeof(dst1));
    memset(dst2, 0, sizeof(dst2));
    ret1 = memcpy(dst1, src, 5);
    ret2 = my_memcpy(dst2, src, 5);
    ASSERT_MEM_EQUAL(dst1, ret1, dst2, ret2, sizeof(dst1), "Copy binary data with nulls");

    // Test 6: Copy with special characters
    strcpy(src, "Test!@#$%^&*()");
    memset(dst1, 0, sizeof(dst1));
    memset(dst2, 0, sizeof(dst2));
    ret1 = memcpy(dst1, src, strlen(src) + 1);
    ret2 = my_memcpy(dst2, src, strlen(src) + 1);
    ASSERT_MEM_EQUAL(dst1, ret1, dst2, ret2, sizeof(dst1), "Copy special characters");

    // Test 7: Copy numbers as bytes
    for (int i = 0; i < 50; i++) {
        src[i] = i;
    }
    memset(dst1, 0, sizeof(dst1));
    memset(dst2, 0, sizeof(dst2));
    ret1 = memcpy(dst1, src, 50);
    ret2 = my_memcpy(dst2, src, 50);
    ASSERT_MEM_EQUAL(dst1, ret1, dst2, ret2, sizeof(dst1), "Copy sequential byte values");

    return 0;
}
