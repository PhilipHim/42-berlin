/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jhimmero <jhimmero@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 15:55:20 by jhimmero          #+#    #+#             */
/*   Updated: 2026/05/05 18:03:32 by jhimmero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	size_t			len;
	unsigned char	*ptr;

	len = ft_strlen(s);
	ptr = (unsigned char *)s;
	if ((unsigned char)c == '\0')
		return ((char *)(ptr + len));
	while (len > 0)
	{
		if (ptr[len] == (unsigned char)c)
			return ((char *)(ptr + len));
		len--;
	}
	if (ptr[0] == (unsigned char)c)
		return ((char *)(ptr));
	return (NULL);
}
