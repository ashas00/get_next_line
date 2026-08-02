/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olprymas <olprymas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/27 12:18:12 by olprymas          #+#    #+#             */
/*   Updated: 2026/06/12 16:19:30 by olprymas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*fd_fill(int fd, char *s)
{
	char	*buf;
	char	*t;
	int		r;

	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (buf == NULL)
		return (free(s), NULL);
	r = 1;
	while (fd_new(s) == 0 && r > 0)
	{
		r = read(fd, buf, BUFFER_SIZE);
		if (r == -1)
			return (free(buf), free(s), NULL);
		buf[r] = '\0';
		t = fd_join(s, buf);
		if (t == NULL)
			return (free(buf), NULL);
		s = t;
	}
	free(buf);
	return (s);
}

char	*get_next_line(int fd)
{
	static char	*s;
	char		*l;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	s = fd_fill(fd, s);
	if (s == NULL)
		return (NULL);
	if (s[0] == '\0')
		return (free(s), s = NULL, NULL);
	l = fd_cut(s);
	if (l == NULL)
		return (free(s), s = NULL, NULL);
	s = fd_rest(s);
	return (l);
}
/*
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;
	int		line_num;

	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("could not open the file test.txt\n");
		return (1);
	}
	line_num = 0;
	while ((line = get_next_line(fd)) != NULL)
	{
		line_num++;
		printf("line %d: %s", line_num, line);
		free(line);
	}
	printf("the file is finished, total lines: %d\n", line_num);
	close(fd);
	return (0);
}
*/