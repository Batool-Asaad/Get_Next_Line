/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basaad <basaad@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 18:27:43 by basaad            #+#    #+#             */
/*   Updated: 2026/01/10 12:26:21 by basaad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	has_newline(char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		if (s[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

static char	*extract_line(char *stash)
{
	char	*line;
	int		i;
	int		j;

	i = 0;
	if (!stash || !stash[0])
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = (char *)malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = stash[j];
		j++;
	}
	line[i] = '\0';
	return (line);
}

static char	*clean_stash(char *stash)
{
	char	*new;
	int		i;
	int		j;

	if (!stash)
		return (NULL);
	i = 0;
	j = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i++])
		return (free(stash), NULL);
	new = (char *)malloc(ft_strlen(stash) - i + 1);
	if (!new)
		return (free(stash), NULL);
	while (stash[i])
		new[j++] = stash[i++];
	new[j] = '\0';
	free(stash);
	return (new);
}

static int	read_to_stash(int fd, char **stash)
{
	char	buf[BUFFER_SIZE + 1];
	char	*temp;
	int		r;

	r = 1;
	while (!has_newline(*stash) && r > 0)
	{
		r = read(fd, buf, BUFFER_SIZE);
		if (r <= 0)
			return (r);
		buf[r] = '\0';
		temp = *stash;
		*stash = ft_strjoin(temp, buf);
		free(temp);
		if (!*stash)
			return (-1);
	}
	return (r);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash)
	{
		stash = ft_strdup("");
		if (!stash)
			return (NULL);
	}
	if (read_to_stash(fd, &stash) == -1)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = extract_line(stash);
	stash = clean_stash(stash);
	return (line);
}
