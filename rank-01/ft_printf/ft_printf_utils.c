/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: philiphimmeroder <philiphimmeroder@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 18:28:16 by jhimmero          #+#    #+#             */
/*   Updated: 2026/05/18 18:07:02 by jhimmero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar_len(char c)
{
	return (write(1, &c, 1));
}

int	ft_putstr_len(char *s)
{
	int	i;
	int	total_len;
	int	res;

	if (!s)
		return (write(1, "(null)", 6));
	i = 0;
	total_len = 0;
	while (s[i])
	{
		res = ft_putchar_len(s[i]);
		if (res == -1)
			return (-1);
		total_len += res;
		i++;
	}
	return (total_len);
}

int	ft_putnbr_len(int n)
{
	long	num;
	int		len;
	int		res;

	num = n;
	len = 0;
	if (num < 0)
	{
		if (write(1, "-", 1) == -1)
			return (-1);
		len++;
		num = -num;
	}
	if (num >= 10)
	{
		res = ft_putnbr_len(num / 10);
		if (res == -1)
			return (-1);
		len += res;
	}
	res = ft_putchar_len((num % 10) + '0');
	if (res == -1)
		return (-1);
	return (len + res);
}

int	ft_putunsignednbr_len(unsigned int n)
{
	int	len;
	int	res;

	len = 0;
	if (n >= 10)
	{
		res = ft_putunsignednbr_len(n / 10);
		if (res == -1)
			return (-1);
		len += res;
	}
	res = ft_putchar_len((n % 10) + '0');
	if (res == -1)
		return (-1);
	return (len + res);
}

int	ft_putnbr_hexa(uintptr_t n, char format)
{
	int		len;
	int		res;
	char	*base;

	len = 0;
	if (format == 'x')
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";
	if (n >= 16)
	{
		res = ft_putnbr_hexa(n / 16, format);
		if (res == -1)
			return (-1);
		len += res;
	}
	res = ft_putchar_len(base[n % 16]);
	if (res == -1)
		return (-1);
	return (len + res);
}
