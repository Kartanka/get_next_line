/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkartash <tkartash@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/14 14:56:15 by tkartash          #+#    #+#             */
/*   Updated: 2026/06/14 15:15:58 by tkartash         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

size_t	ft_strlen(const char *s);
char	*ft_strchr(const char *s, int c);
void	*ft_memcpy(void *dst, const void *src, size_t len);
char	*gnl_strjoin(char *s1, char *s2);
char	*ft_strdup(const char *s);
char	*read_buffer(int fd, char *buffer_read);
char	*fetch_line(char *buffer_read);
char	*cut_buffer(char *buffer_read, char *ptr_n);
char	*get_next_line(int fd);

#endif
