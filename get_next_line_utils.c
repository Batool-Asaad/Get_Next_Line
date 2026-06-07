/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basaad <basaad@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 18:36:58 by basaad            #+#    #+#             */
/*   Updated: 2026/01/10 12:34:22 by basaad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(char *str)
{
	int	len;

	if (!str)
		return (0);
	len = 0;
	while (str[len])
		len++;
	return (len);
}

char	*ft_strdup(char *s)
{
	int		i;
	int		len;
	char	*dup_s;

	len = ft_strlen(s);
	dup_s = (char *)malloc(len + 1);
	if (!dup_s)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup_s[i] = s[i];
		i++;
	}
	dup_s[i] = '\0';
	return (dup_s);
}

char	*ft_strjoin(char *s1, char *s2)
{
	int		i;
	int		j;
	int		new_size;
	char	*new_str;

	new_size = ft_strlen(s1) + ft_strlen(s2);
	new_str = malloc(new_size + 1);
	if (!new_str)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		new_str[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		new_str[i] = s2[j];
		i++;
		j++;
	}
	new_str[i] = '\0';
	return (new_str);
}
