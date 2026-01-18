#ifndef UTILS_H

#define UTILS_H

#include <unistd.h>

size_t  ft_strlen(const char *str);
char	*ft_strdup(const char *str);
int	ft_atoi(const char *str);
char	**ft_split(char const *s, char c);
void    free_2darr(char **strings);


#endif