
#include "libasm.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

/* Affichage du résultat d'un test */
#define TEST(name, condition) \
    do { \
        if (condition) \
            printf("[OK]   %s\n", name); \
        else \
            printf("[FAIL] %s\n", name); \
    } while (0)

/* Convertit un résultat en -1, 0 ou 1 */
static int sign(int value)
{
    if (value < 0)
        return (-1);
    if (value > 0)
        return (1);
    return (0);
}

/* ========================================= */
/*              TEST FT_STRLEN               */
/* ========================================= */

static void test_strlen(void)
{
    printf("\n===== FT_STRLEN =====\n");

    TEST("Chaîne normale",
        ft_strlen("Bonjour") == strlen("Bonjour"));

    TEST("Chaîne vide",
        ft_strlen("") == strlen(""));

    TEST("Un seul caractère",
        ft_strlen("A") == strlen("A"));
}

/* ========================================= */
/*              TEST FT_STRCPY               */
/* ========================================= */

static void test_strcpy(void)
{
    char dest1[50];
    char dest2[50];
    char *result;

    printf("\n===== FT_STRCPY =====\n");

    result = ft_strcpy(dest1, "Bonjour");
    strcpy(dest2, "Bonjour");

    TEST("Copie du texte",
        strcmp(dest1, dest2) == 0);

    TEST("Retourne l'adresse destination",
        result == dest1);

    ft_strcpy(dest1, "");

    TEST("Copie d'une chaîne vide",
        dest1[0] == '\0');
}

/* ========================================= */
/*              TEST FT_STRCMP               */
/* ========================================= */

static void test_strcmp(void)
{
    printf("\n===== FT_STRCMP =====\n");

    TEST("Chaînes identiques",
        ft_strcmp("Bonjour", "Bonjour") == 0);

    TEST("Première chaîne plus petite",
        sign(ft_strcmp("ABC", "ABD")) ==
        sign(strcmp("ABC", "ABD")));

    TEST("Première chaîne plus grande",
        sign(ft_strcmp("ZEBRE", "CHAT")) ==
        sign(strcmp("ZEBRE", "CHAT")));

    TEST("Chaîne vide",
        sign(ft_strcmp("", "ABC")) ==
        sign(strcmp("", "ABC")));
}

/* ========================================= */
/*               TEST FT_WRITE               */
/* ========================================= */

static void test_write(void)
{
    int pipefd[2];
    char buffer[20] = {0};
    ssize_t result;

    printf("\n===== FT_WRITE =====\n");

    if (pipe(pipefd) == -1)
    {
        perror("pipe");
        return;
    }

    result = ft_write(pipefd[1], "Bonjour", 7);
    close(pipefd[1]);

    read(pipefd[0], buffer, sizeof(buffer));
    close(pipefd[0]);

    TEST("Écriture de 7 octets",
        result == 7 && strcmp(buffer, "Bonjour") == 0);

    errno = 0;
    result = ft_write(-1, "A", 1);

    TEST("Gestion d'un mauvais descripteur",
        result == -1 && errno == EBADF);
}

/* ========================================= */
/*                TEST FT_READ               */
/* ========================================= */

static void test_read(void)
{
    int pipefd[2];
    char buffer[20] = {0};
    ssize_t result;

    printf("\n===== FT_READ =====\n");

    if (pipe(pipefd) == -1)
    {
        perror("pipe");
        return;
    }

    write(pipefd[1], "Bonjour", 7);
    close(pipefd[1]);

    result = ft_read(pipefd[0], buffer, 7);
    close(pipefd[0]);

    TEST("Lecture de 7 octets",
        result == 7 && strcmp(buffer, "Bonjour") == 0);

    errno = 0;
    result = ft_read(-1, buffer, 7);

    TEST("Gestion d'un mauvais descripteur",
        result == -1 && errno == EBADF);
}

/* ========================================= */
/*               TEST FT_STRDUP              */
/* ========================================= */

static void test_strdup(void)
{
    char *copy;

    printf("\n===== FT_STRDUP =====\n");

    copy = ft_strdup("Bonjour");

    TEST("Copie du texte",
        copy != NULL && strcmp(copy, "Bonjour") == 0);

    TEST("Nouvelle zone mémoire",
        copy != NULL && copy != (char *)"Bonjour");

    free(copy);

    copy = ft_strdup("");

    TEST("Duplication d'une chaîne vide",
        copy != NULL && strcmp(copy, "") == 0);

    free(copy);
}

/* ========================================= */
/*                  MAIN                     */
/* ========================================= */

int main(void)
{
    printf("=================================\n");
    printf("       TESTS DU PROJET LIBASM     \n");
    printf("=================================\n");

    test_strlen();
    test_strcpy();
    test_strcmp();
    test_write();
    test_read();
    test_strdup();

    printf("\n=================================\n");
    printf("          FIN DES TESTS           \n");
    printf("=================================\n");

    return (0);
}
