#include <stdio.h>
#include <stddef.h>




size_t ft_strlen(const char *str);
char* ft_strcpy( char *dest, const char *source);

int main(void)
{

	char dest[100];


    ft_strcpy(dest, "Bonjour");

    printf("Copie : %s\n", dest);
    printf("Longueur : %zu\n", ft_strlen(dest));
	
    printf("Résultat : %zu\n", ft_strlen("Bonjour"));
    printf("Résultat : %zu\n", ft_strlen("CHAT"));
    printf("Résultat : %zu\n", ft_strlen(""));

    return (0);
}