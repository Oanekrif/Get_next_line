/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanekrif <oanekrif@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 11:15:31 by oanekrif          #+#    #+#             */
/*   Updated: 2026/12/16 17:15:25 by oanekrif         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

static char	*read_helper(char *s_ptr, char *buf)
{
	char	*line;

	line = gnl_strjoin(s_ptr, buf);
	free(s_ptr);
	free(buf);
	return (line);
}

static char	*read_fd(int fd, char *s_ptr)
{
	char	*buff;
	int		r;

	r = 1;
	while (r > 0 && !gnl_strchr(s_ptr, '\n'))
	{
		buff = malloc((size_t)BUFFER_SIZE + 1);
		if (!buff)
			return (free(s_ptr), NULL);
		r = read(fd, buff, BUFFER_SIZE);
		if (r == -1)
			return (free(buff), free(s_ptr), NULL);
		buff[r] = '\0';
		if (r == 0)
		{
			free(buff);
			break ;
		}
		s_ptr = read_helper(s_ptr, buff);
		if (!s_ptr)
			return (NULL);
	}
	return (s_ptr);
}

char	*get_next_line(int fd)
{
	static char	*s_ptr;
	char		*line;

	if (fd < 0 || BUFFER_SIZE < 1 || (size_t)BUFFER_SIZE == SIZE_MAX)
		return (NULL);
	s_ptr = read_fd(fd, s_ptr);
	if (!s_ptr)
		return (NULL);
	if (gnl_strlen(s_ptr) == 0)
	{
		free(s_ptr);
		s_ptr = NULL;
		return (NULL);
	}
	line = get_line(&s_ptr);
	if (!line)
		return (NULL);
	return (line);
}
