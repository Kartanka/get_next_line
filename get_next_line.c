/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkartash <tkartash@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/14 14:56:36 by tkartash          #+#    #+#             */
/*   Updated: 2026/06/16 16:26:54 by tkartash         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*read_buffer(int fd, char *buffer_read)
{
	char	*buf;
	int		read_bytes;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	read_bytes = 1;
	while (!ft_strchr(buffer_read, '\n') && read_bytes > 0)
	{
		read_bytes = read(fd, buf, BUFFER_SIZE);
		if (read_bytes < 0)
		{
			free(buf);
			free(buffer_read);
			return (NULL);
		}
		buf[read_bytes] = '\0';
		buffer_read = gnl_strjoin(buffer_read, buf);
		if (!buffer_read)
		{
			free(buf);
			free(buffer_read);
			return (NULL);
		}
	}
	free(buf);
	return (buffer_read);
}

char	*fetch_line(char *buffer_read)
{
	char	*nline;
	int		indx_n;

	if (!*buffer_read)
		return (NULL);
	indx_n = 0;
	while (buffer_read[indx_n] && buffer_read[indx_n] != '\n')
		indx_n++;
	nline = (char *)malloc(indx_n + 2);
	if (!nline)
		return (NULL);
	ft_memcpy(nline, buffer_read, indx_n + 1);
	nline[indx_n + 1] = '\0';
	return (nline);
}

char	*cut_buffer(char *buffer_read, char *ptr_n)
{
	char	*buffer_remainder;
	int		len_bufread;

	if (!ptr_n)
	{
		free(buffer_read);
		return (NULL);
	}
	len_bufread = ft_strlen(buffer_read);
	buffer_remainder = (char *)malloc((buffer_read + len_bufread) - ptr_n);
	if (!buffer_remainder)
		return (NULL);
	ft_memcpy(buffer_remainder, ptr_n + 1, (buffer_read + len_bufread) - ptr_n);
	free(buffer_read);
	return (buffer_remainder);
}

char	*get_next_line(int fd)
{
	char		*nline;
	static char	*buffer_read;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer_read = read_buffer(fd, buffer_read);
	if (!buffer_read)
	{
		free(buffer_read);
		return (NULL);
	}
	nline = fetch_line(buffer_read);
	buffer_read = cut_buffer(buffer_read, ft_strchr(buffer_read, '\n'));
	return (nline);
}
