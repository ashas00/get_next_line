/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olprymas <olprymas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:18:12 by olprymas          #+#    #+#             */
/*   Updated: 2026/06/15 14:53:59 by olprymas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	fd_new(char *s)
{
	int	i;

	i = 0;
	if (s == NULL)
		return (0);
	while (s[i] != '\0')
	{
		if (s[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

int	fd_len(char *s)
{
	int	i;

	i = 0;
	if (s == NULL)
		return (0);
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*fd_join(char *s, char *buf)
{
	int		len;
	int		b;
	int		t;
	char	*r;
	int		i;

	i = -1;
	len = fd_len(s);
	b = fd_len(buf);
	t = len + b;
	r = malloc(sizeof(char) * (t + 1));
	if (r == NULL)
		return (free(s), NULL);
	while (++i < len)
		r[i] = s[i];
	while (i < t)
	{
		r[i] = buf[i - len];
		i++;
	}
	r[i] = '\0';
	if (s != NULL)
		free(s);
	return (r);
}

char	*fd_cut(char *s)
{
	int		end;
	int		i;
	char	*l;

	i = 0;
	end = 0;
	if (s == NULL || s[0] == '\0')
		return (NULL);
	while (s[end] != '\n' && s[end] != '\0')
		end++;
	if (s[end] == '\n')
		end++;
	l = malloc(sizeof(char) * (end + 1));
	if (l == NULL)
		return (NULL);
	while (i < end)
	{
		l[i] = s[i];
		i++;
	}
	l[i] = '\0';
	return (l);
}

char	*fd_rest(char *s)
{
	int		sk;
	int		len;
	int		i;
	char	*r;

	sk = 0;
	i = 0;
	while (s[sk] != '\n' && s[sk] != '\0')
		sk++;
	if (s[sk] == '\0')
		return (free(s), NULL);
	sk++;
	len = fd_len(s + sk);
	if (len == 0)
		return (free(s), NULL);
	r = malloc(sizeof(char) * (len + 1));
	if (r == NULL)
		return (free(s), NULL);
	while (s[sk] != '\0')
		r[i++] = s[sk++];
	r[i] = '\0';
	return (free(s), r);
}
