#include <stdio.h>
#include <stddef.h>

size_t ft_strlen(const char *str);
char* ft_strcpy( char *dest, const char *source);
int ft_strcmp(const char *s1, const char *s2);

int main(void)
{

	char dest[100];


    ft_strcpy(dest, "Bonjour");

    printf("Copie strcpy : %s\n", dest);
    printf("Longueur strcpy : %zu\n", ft_strlen(dest));
	
    printf("Résultat strlen : %zu\n", ft_strlen("Bonjour"));
    printf("Résultat strlen : %zu\n", ft_strlen("CHAT"));
    printf("Résultat strlen : %zu\n", ft_strlen(""));

	 printf("Test 1 strcmp : %d\n", ft_strcmp("CHAT", "CHAT"));
    printf("Test 2 strcmp : %d\n", ft_strcmp("CHAT", "CHIEN"));
    printf("Test 3 strcmp : %d\n", ft_strcmp("ZEBRE", "CHAT"));
    printf("Test 4 strcmp : %d\n", ft_strcmp("", ""));

    return (0);
}