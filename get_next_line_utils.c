#include "get_next_line.h"

size_t	ft_strlen(const char *theString)
{
	int	i;

	i = 0;
	if (!theString)
		return (0);
	while (theString[i])
		i++;
	return (i);
}
char	*ft_strchr(char *s, int c)
{
	int	i;

	i = 0;
	if (!s)
		return (0);
	if (c == '\0')
		return ((char *)&s[ft_strlen(s)]);
	while (s[i] != '\0')
	{
		if (s[i] == (char) c)
			return ((char *)&s[i]);
		i++;
	}
	return (0);
}

char	*ft_join(char *s1, char *s2)
{
	int		sizetotal;
	char	*res;
	int		i;
	int		j;

    if (!s1)
    {
        s1 = (char *)malloc(1);
        if (!s1)
            return (NULL);
        s1[0] = '\0';
    }
    if (!s2)
	{
		free(s1);
        return (NULL);
	}
    sizetotal = ft_strlen(s1) + ft_strlen(s2);
    res = (char *)malloc(sizeof(char) * (sizetotal + 1));
    if (!res)
	{
		free(s1);
        return (NULL);
	}
    i = 0;
	while (s1[i] != 0)
	{
		res[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j] != 0)
	{
		res[i] = s2[j];
		i++;
		j++;
	}
	free(s1); 
	res[sizetotal] = 0;
	return (res);
}
