// test_main.c (nicht abgeben!)
#include <stdio.h>
#include "libft.h"

int main(void)
{
    // ft_isalpha
    printf("isalpha 'a': %d\n", ft_isalpha('a'));  // 1
    printf("isalpha '1': %d\n", ft_isalpha('1'));  // 0

    // ft_isdigit
    printf("isdigit '9': %d\n", ft_isdigit('9'));  // 1
    printf("isdigit 'a': %d\n", ft_isdigit('a'));  // 0

    // ft_isalnum
    printf("isalnum 'a': %d\n", ft_isalnum('a'));  // 1
    printf("isalnum '1': %d\n", ft_isalnum('1'));  // 1
    printf("isalnum '!': %d\n", ft_isalnum('!'));  // 0

    // ft_isascii
    printf("isascii 127: %d\n", ft_isascii(127));  // 1
    printf("isascii 128: %d\n", ft_isascii(128));  // 0

    // ft_isprint
    printf("isprint ' ': %d\n", ft_isprint(' '));  // 1
    printf("isprint 31:  %d\n", ft_isprint(31));   // 0

    // ft_strlen
    printf("strlen 'hallo': %zu\n", ft_strlen("hallo"));  // 5
    printf("strlen '':      %zu\n", ft_strlen(""));        // 0

    return (0);
}
