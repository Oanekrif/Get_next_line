/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanekrif <oanekrif@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 11:15:21 by oanekrif          #+#    #+#             */
/*   Updated: 2026/12/16 17:15:01 by oanekrif         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>
# include <inttypes.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif

# ifndef ARR_SIZE
#  define ARR_SIZE 1024
# endif

int		gnl_strlen(char *str);
char	*gnl_strchr(char *s, int c);
char	*gnl_substr(char *s, int start, int len);
char	*gnl_strjoin(char *s1, char *s2);
char	*get_next_line(int fd);

#endif