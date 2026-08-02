/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bunus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olprymas <olprymas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/27 12:18:12 by olprymas          #+#    #+#             */
/*   Updated: 2026/06/12 16:31:55 by olprymas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
	static char	*s[1024];
	char		*l;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	s[fd] = fd_fill(fd, s[fd]);
	if (s[fd] == NULL)
		return (NULL);
	if (s[fd][0] == '\0')
		return (free(s[fd]), s[fd] = NULL, NULL);
	l = fd_cut(s[fd]);
	s[fd] = fd_rest(s[fd]);
	return (l);
}
/*
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd1 = open("test1.txt", O_RDONLY);
	int		fd2 = open("test2.txt", O_RDONLY);
	int		fd3 = open("test3.txt", O_RDONLY);
	char	*l1, *l2, *l3;

	if (fd1 == -1 || fd2 == -1 || fd3 == -1)
		return (1);
	
	// Читаем в цикле, пока хотя бы один файл отдает строки
	do
	{
		l1 = get_next_line(fd1);
		l2 = get_next_line(fd2);
		l3 = get_next_line(fd3);
		
		if (l1) { printf("fd1: %s", l1); free(l1); }
		if (l2) { printf("fd2: %s", l2); free(l2); }
		if (l3) { printf("fd3: %s", l3); free(l3); }
	} while (l1 != NULL || l2 != NULL || l3 != NULL);

	close(fd1);
	close(fd2);
	close(fd3);
	return (0);
}
*/
