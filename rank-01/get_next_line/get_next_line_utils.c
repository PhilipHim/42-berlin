/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jhimmero <jhimmero@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 14:07:46 by jhimmero          #+#    #+#             */
/*   Updated: 2026/06/04 14:07:47 by jhimmero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

char	*ft_strjoin(char *stash, char *buf)
{
	char	*join;
	char	*ptr;
	char	*s1;

	if (!stash)
	{
		stash = malloc(1);
		if (!stash)
			return (NULL);
		stash[0] = '\0';
	}
	join = malloc(ft_strlen(stash) + ft_strlen(buf) + 1);
	if (!join)
		return (free(stash), NULL);
	ptr = join;
	s1 = stash;
	while (*s1)
		*ptr++ = *s1++;
	while (*buf)
		*ptr++ = *buf++;
	*ptr = '\0';
	free(stash);
	return (join);
}
