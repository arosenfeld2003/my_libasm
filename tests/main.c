#include <stdio.h>
#include <stdlib.h>

// Test function declarations
int test_strlen(void);
int test_strchr(void);
int test_memset(void);
int test_memcpy(void);
int test_strcmp(void);
int test_strncmp(void);
int test_strcasecmp(void);
int test_memmove(void);
int test_index(void);
int test_write(void);
int test_read(void);

typedef struct {
    const char *name;
    int (*test_func)(void);
    int enabled;
} test_suite_t;

int main(void)
{
    test_suite_t tests[] = {
        // Phase 1: Foundation
        {"my_strlen", test_strlen, 1},
        {"my_strchr", test_strchr, 0},

        // Phase 2: Memory Operations
        {"my_memset", test_memset, 0},
        {"my_memcpy", test_memcpy, 0},

        // Phase 3: String Comparisons
        {"my_strcmp", test_strcmp, 0},
        {"my_strncmp", test_strncmp, 0},
        {"my_strcasecmp", test_strcasecmp, 0},

        // Phase 4: Advanced Operations
        {"my_memmove", test_memmove, 0},
        {"my_index", test_index, 0},

        // Phase 5: System Calls
        {"my_write", test_write, 0},
        {"my_read", test_read, 0},
    };

    int total_tests = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;
    int failed = 0;
    int skipped = 0;

    printf("\n=== Running libasm Test Suite ===\n\n");

    for (int i = 0; i < total_tests; i++) {
        if (!tests[i].enabled) {
            printf("⊘ SKIP: %s (not yet implemented)\n", tests[i].name);
            skipped++;
            continue;
        }

        printf("Testing %s...\n", tests[i].name);
        int result = tests[i].test_func();

        if (result == 0) {
            printf("✓ PASS: %s\n", tests[i].name);
            passed++;
        } else {
            printf("✗ FAIL: %s\n", tests[i].name);
            failed++;
        }
        printf("\n");
    }

    printf("=== Test Results ===\n");
    printf("Passed:  %d\n", passed);
    printf("Failed:  %d\n", failed);
    printf("Skipped: %d\n", skipped);
    printf("Total:   %d\n", total_tests);

    if (failed > 0) {
        printf("\n❌ Some tests failed!\n");
        return 1;
    } else if (passed == 0) {
        printf("\n⚠️  No tests were run!\n");
        return 1;
    } else {
        printf("\n✅ All tests passed!\n");
        return 0;
    }
}
