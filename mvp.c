#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
# include <stddef.h>
#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (*s)
	{
		i++;
		s++;
	}
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	char	*ptr;

	if (!s)
		return (0);
	ptr = (char *)s;
	while (*ptr)
	{
		if (*ptr == (char)c)
			return (ptr);
		ptr++;
	}
	if (*ptr == (char)c)
		return (ptr);
	return (0);
}

void	*ft_memcpy(void *dst, const void *src, size_t len)
{
	unsigned char		*d;
	const unsigned char	*s;

	if (!dst && !src)
		return (NULL);
	d = (unsigned char *) dst;
	s = (const unsigned char *) src;
	while (len--)
		*d++ = *s++;
	return (dst);
}

char	*gnl_strjoin(char *s1, char *s2)
{
	char	*ptr;
	size_t	len1;
	size_t	len2;

	if (!s1)
	{
		s1 = (char *)malloc(1);
		*s1 = '\0';
	}
	if (!s1 ||!s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	ptr = (char *)malloc(len1 + len2 + 1);
	if (!ptr)
		return (NULL);
	ft_memcpy(ptr, s1, len1);
	ft_memcpy(ptr + len1, s2, len2 + 1);
	free(s1);
	return (ptr);
}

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
			return (NULL);
		}
		buf[read_bytes] = '\0';
		buffer_read = gnl_strjoin(buffer_read, buf);
	}
	free(buf);
	return (buffer_read);
}

char	*fetch_line(char *buffer_read)
{
	char	*nline;
	int		indx_n;

	if(!*buffer_read)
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
	buffer_remainder = (char *)malloc((buffer_read + len_bufread)- ptr_n);
	if (!buffer_remainder)
		return (NULL);
	ft_memcpy(buffer_remainder, ptr_n + 1, (buffer_read + len_bufread)- ptr_n);
	free(buffer_read);
	return (buffer_remainder);
}

int	main()
{

	int fd = open("42.txt", O_RDWR);
	// printf("write returns %d\n", write(fd, "There are two \\n in the middle \nhere\n and no \\n at the end===", 60));
	static char	*buffer_read;
	buffer_read = read_buffer(fd, buffer_read);
	printf("%s", buffer_read);
	char	*next_line = fetch_line(buffer_read);
	printf("=============== next line is: %s===", next_line);
	buffer_read = cut_buffer(buffer_read, ft_strchr(buffer_read, '\n'));
	printf("\n buffer renainder: %s lenght of buffer_remainder: %d", buffer_read, ft_strlen(buffer_read));

}
