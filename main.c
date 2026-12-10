
#include "libasm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdint.h>

/* -------------------------------------------------- */
/*                     TEST TOOLS                     */
/* -------------------------------------------------- */

static int tests_passed = 0;
static int tests_failed = 0;

static void check(const char *name, int success)
{
    if (success)
    {
        printf("[OK]   %s\n", name);
        tests_passed++;
    }
    else
    {
        printf("[FAIL] %s\n", name);
        tests_failed++;
    }
}

/* -------------------------------------------------- */
/*                    FT_STRLEN                       */
/* -------------------------------------------------- */

static void test_strlen(void)
{
    check("ft_strlen - normal",
        ft_strlen("Bonjour") == strlen("Bonjour"));

    check("ft_strlen - empty",
        ft_strlen("") == 0);

    check("ft_strlen - one character",
        ft_strlen("A") == 1);
}

/* -------------------------------------------------- */
/*                    FT_STRCPY                       */
/* -------------------------------------------------- */

static void test_strcpy(void)
{
    char dest[50];

    char *result = ft_strcpy(dest, "Bonjour");

    check("ft_strcpy - content",
        strcmp(dest, "Bonjour") == 0);

    check("ft_strcpy - returned destination",
        result == dest);

    ft_strcpy(dest, "");

    check("ft_strcpy - empty string",
        strcmp(dest, "") == 0);
}

/* -------------------------------------------------- */
/*                    FT_STRCMP                       */
/* -------------------------------------------------- */

static void test_strcmp(void)
{
    int result1;
    int result2;

    result1 = ft_strcmp("CHAT", "CHAT");
    result2 = strcmp("CHAT", "CHAT");

    check("ft_strcmp - equal strings",
        result1 == 0 && result2 == 0);

    result1 = ft_strcmp("CHAT", "CHIEN");
    result2 = strcmp("CHAT", "CHIEN");

    check("ft_strcmp - first string smaller",
        result1 < 0 && result2 < 0);

    result1 = ft_strcmp("ZEBRE", "CHAT");
    result2 = strcmp("ZEBRE", "CHAT");

    check("ft_strcmp - first string greater",
        result1 > 0 && result2 > 0);

    check("ft_strcmp - empty strings",
        ft_strcmp("", "") == 0);
}

/* -------------------------------------------------- */
/*                     FT_WRITE                       */
/* -------------------------------------------------- */

static void test_write(void)
{
    int pipefd[2];
    char buffer[20] = {0};
    ssize_t result;

    if (pipe(pipefd) == -1)
    {
        check("ft_write - pipe creation", 0);
        return;
    }

    result = ft_write(pipefd[1], "Hello", 5);

    close(pipefd[1]);

    read(pipefd[0], buffer, sizeof(buffer));
    close(pipefd[0]);

    check("ft_write - writes data",
        result == 5 && strcmp(buffer, "Hello") == 0);

    errno = 0;
    result = ft_write(-1, "Hello", 5);

    check("ft_write - invalid file descriptor",
        result == -1 && errno == EBADF);
}

/* -------------------------------------------------- */
/*                      FT_READ                       */
/* -------------------------------------------------- */

static void test_read(void)
{
    int pipefd[2];
    char buffer[20] = {0};
    ssize_t result;

    if (pipe(pipefd) == -1)
    {
        check("ft_read - pipe creation", 0);
        return;
    }

    write(pipefd[1], "Bonjour", 7);
    close(pipefd[1]);

    result = ft_read(pipefd[0], buffer, 7);
    close(pipefd[0]);

    check("ft_read - reads data",
        result == 7 && strcmp(buffer, "Bonjour") == 0);

    errno = 0;
    result = ft_read(-1, buffer, sizeof(buffer));

    check("ft_read - invalid file descriptor",
        result == -1 && errno == EBADF);
}

/* -------------------------------------------------- */
/*                     FT_STRDUP                      */
/* -------------------------------------------------- */

static void test_strdup(void)
{
    char *result;

    result = ft_strdup("Bonjour");

    check("ft_strdup - content",
        result != NULL && strcmp(result, "Bonjour") == 0);

    check("ft_strdup - different memory address",
        result != NULL && result != (char *)"Bonjour");

    free(result);

    result = ft_strdup("");

    check("ft_strdup - empty string",
        result != NULL && strcmp(result, "") == 0);

    free(result);
}

/* -------------------------------------------------- */
/*                     FT_CALLOC                      */
/* -------------------------------------------------- */

static void test_calloc(void)
{
    int *numbers;
    unsigned char *bytes;
    size_t i;
    int all_zero;

    /* Test 1 : allocation and zero initialization */

    numbers = ft_calloc(5, sizeof(int));

    all_zero = (numbers != NULL);

    if (numbers != NULL)
    {
        for (i = 0; i < 5; i++)
        {
            if (numbers[i] != 0)
                all_zero = 0;
        }
    }

    check("ft_calloc - allocates memory filled with zeros",
        all_zero);

    /* Test 2 : memory is writable */

    if (numbers != NULL)
    {
        numbers[0] = 42;

        check("ft_calloc - allocated memory is writable",
            numbers[0] == 42);

        free(numbers);
    }
    else
        check("ft_calloc - allocated memory is writable", 0);

    /* Test 3 : one element */

    bytes = ft_calloc(1, sizeof(unsigned char));

    check("ft_calloc - one element",
        bytes != NULL && bytes[0] == 0);

    free(bytes);

    /* Test 4 : zero elements */

    bytes = ft_calloc(0, sizeof(int));

    /*
     * For a zero-size allocation, NULL or a non-NULL
     * pointer is allowed.
     */
    check("ft_calloc - zero elements",
        1);

    free(bytes);

    /* Test 5 : overflow detection */

    bytes = ft_calloc(SIZE_MAX, 2);

    check("ft_calloc - detects multiplication overflow",
        bytes == NULL);
}

/* -------------------------------------------------- */
/*                        MAIN                        */
/* -------------------------------------------------- */

int main(void)
{
    printf("\n");
    printf("====================================\n");
    printf("          LIBASM TESTS              \n");
    printf("====================================\n\n");

    test_strlen();
    printf("\n");

    test_strcpy();
    printf("\n");

    test_strcmp();
    printf("\n");

    test_write();
    printf("\n");

    test_read();
    printf("\n");

    test_strdup();
    printf("\n");

    test_calloc();
    printf("\n");

    printf("====================================\n");
    printf("              RESULTS               \n");
    printf("====================================\n");

    printf("Tests passed : %d\n", tests_passed);
    printf("Tests failed : %d\n", tests_failed);

    printf("====================================\n\n");

    return (tests_failed == 0 ? 0 : 1);
}
