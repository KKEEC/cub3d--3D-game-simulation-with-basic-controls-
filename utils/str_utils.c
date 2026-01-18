#include <unistd.h>
#include <stdlib.h>

size_t  ft_strlen(const char *str)
{
    int i;

    i = 0;
    while (str[i])
        i++;
    return i;
}

char	*ft_strdup(const char *str)
{
    size_t	len;
    char	*dup;
    size_t  i;
    
    i = 0;
    if (!str)
        return NULL;
    len = ft_strlen(str);
    dup = malloc(len + 1);
    if (dup == NULL)
        return (NULL);
    while (i < len)
    {
        dup[i] = str[i];
        i++;
    }
    dup[i] = '\0';
    return (dup);
}
