/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maricamp <maricamp@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 11:21:36 by maricamp          #+#    #+#             */
/*   Updated: 2025/12/11 13:58:15 by maricamp         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*free_and_null(void *ptr)
{
	if (ptr)
		free(ptr);
	return (NULL);
}

char	*read_file(int fd, char *line)
{
	char	*buffer;
	ssize_t	read_bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free_and_null(line));
	read_bytes = 1;
	while (read_bytes > 0)
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes == -1)
			return (free_and_null(buffer));
		buffer[read_bytes] = '\0';
		line = ft_join(line, buffer);
		if (!line)
			return (free_and_null(buffer));
		if (ft_strchr (buffer, '\n'))
			break ;
	}
	free (buffer);
	return (line);
}

char	*ft_extract_line(char *line)
{
	size_t	i;
	char	*extract_line;
	size_t	len;

	i = 0;
	if (!line[i])
		return (NULL);
	while (line[i] && line[i] != '\n')
		i++;
	len = i;
	if (line[i] == '\n')
		len++;
	extract_line = malloc(len + 1);
	if (!extract_line)
		return (0);
	i = 0;
	while (line[i] && line[i] != '\n')
	{
		extract_line[i] = line[i];
		i++;
	}
	if (line[i] && line[i] == '\n')
		extract_line[i++] = '\n';
	extract_line[i] = '\0';
	return (extract_line);
}

char	*new_line(char *line)
{
	int		i;
	int		j;
	char	*str;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	if (!line[i])
	{
		free(line);
		return (NULL);
	}
	str = malloc(ft_strlen(line) - i + 1);
	if (!str)
	{
		free(line);
		return (0);
	}
	i++;
	j = 0;
	while (line[i])
		str[j++] = line[i++];
	str[j] = '\0';
	free(line);
	return (str);
}

char	*get_next_line(int fd)
{
	static char	*line;
	char		*line_extracted;

	if (!ft_error_control(fd))
	{
		if (line)
		{
			free(line);
			line = NULL;
		}
		return (NULL);
	}
	line = read_file(fd, line);
	if (!line)
		return (0);
	line_extracted = ft_extract_line(line);
	if (!line_extracted)
	{
		free(line);
		line = NULL;
		return (NULL);
	}
	line = new_line(line);
	return (line_extracted);
}
