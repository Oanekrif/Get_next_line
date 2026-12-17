/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanekrif <oanekrif@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 11:15:16 by oanekrif          #+#    #+#             */
/*   Updated: 2026/12/16 17:14:37 by oanekrif         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*get_line(char **s_ptr)
{
	int		i;
	char	*rest;
	char	*temp;

	i = 0;
	while ((*s_ptr)[i] && (*s_ptr)[i] != '\n')
		i++;
	if ((*s_ptr)[i] == '\n')
		i++;
	temp = gnl_substr(*s_ptr, 0, i);
	rest = gnl_substr(*s_ptr, i, gnl_strlen(*s_ptr));
	free(*s_ptr);
	*s_ptr = rest;
	if (!rest || !temp)
	{
		free(rest);
		free(temp);
		*s_ptr = NULL;
		return (NULL);
	}
	return (temp);
}

static char	*read_fd(char *s_ptr, char *buf)
{
	char	*buff;

	buff = gnl_strjoin(s_ptr, buf);
	free(s_ptr);
	return (buff);
}

static char	*read_file(int fd, char *s_ptr)
{
	char	*buf;
	int		r;

	r = 1;
	while (r > 0 && !gnl_strchr(s_ptr, '\n'))
	{
		buf = malloc((size_t)BUFFER_SIZE + 1);
		if (!buf)
			return (free(s_ptr), NULL);
		r = read(fd, buf, BUFFER_SIZE);
		if (r == -1)
			return (free(buf), free(s_ptr), NULL);
		buf[r] = '\0';
		if (r == 0)
		{
			free(buf);
			break ;
		}
		s_ptr = read_fd(s_ptr, buf);
		free(buf);
		if (!s_ptr)
			return (NULL);
	}
	return (s_ptr);
}

char	*get_next_line(int fd)
{
	static char	*s_ptr[ARR_SIZE];
	char		*line;

	if (fd < 0 || fd >= ARR_SIZE || BUFFER_SIZE < 1
		|| (size_t)BUFFER_SIZE == SIZE_MAX)
		return (NULL);
	s_ptr[fd] = read_file(fd, s_ptr[fd]);
	if (!s_ptr[fd])
		return (NULL);
	if (gnl_strlen(s_ptr[fd]) == 0)
	{
		free(s_ptr[fd]);
		s_ptr[fd] = NULL;
		return (NULL);
	}
	line = get_line(&s_ptr[fd]);
	if (!line)
		return (NULL);
	return (line);
}
