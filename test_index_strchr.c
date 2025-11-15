#include <stdio.h>
#include <string.h>
#include <strings.h>

int main(void)
{
    const char *test = "Hello, World!";

    printf("Testing: \"%s\"\n\n", test);

    // Test 1: Find 'o'
    printf("Looking for 'o':\n");
    printf("  strchr: %p -> %s\n", strchr(test, 'o'), strchr(test, 'o'));
    printf("  index:  %p -> %s\n", index(test, 'o'), index(test, 'o'));
    printf("  Same? %s\n\n", strchr(test, 'o') == index(test, 'o') ? "YES" : "NO");

    // Test 2: Find 'z' (not found)
    printf("Looking for 'z' (not found):\n");
    printf("  strchr: %p\n", strchr(test, 'z'));
    printf("  index:  %p\n", index(test, 'z'));
    printf("  Same? %s\n\n", strchr(test, 'z') == index(test, 'z') ? "YES" : "NO");

    // Test 3: Find null terminator
    printf("Looking for '\\0':\n");
    printf("  strchr: %p\n", strchr(test, '\0'));
    printf("  index:  %p\n", index(test, '\0'));
    printf("  Same? %s\n\n", strchr(test, '\0') == index(test, '\0') ? "YES" : "NO");

    return 0;
}
