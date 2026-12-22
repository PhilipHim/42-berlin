/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: philiphimmeroder <philiphimmeroder@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 15:47:29 by jhimmero          #+#    #+#             */
/*   Updated: 2026/05/18 18:06:50 by jhimmero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putptr(void *ptr)
{
	int	len;
	int	res;

	res = 0;
	len = 0;
	if (!ptr)
		return (write(1, "(nil)", 5));
	len = write(1, "0x", 2);
	if (len == -1)
		return (-1);
	res = ft_putnbr_hexa((uintptr_t)ptr, 'x');
	if (res == -1)
		return (-1);
	return (res + len);
}

int	check_condition(char c, va_list *args)
{
	if (c == 'c')
		return (ft_putchar_len(va_arg(*args, int)));
	else if (c == 's')
		return (ft_putstr_len(va_arg(*args, char *)));
	else if (c == 'd' || c == 'i')
		return (ft_putnbr_len(va_arg(*args, int)));
	else if (c == 'u')
		return (ft_putunsignednbr_len(va_arg(*args, unsigned int)));
	else if (c == 'x' || c == 'X')
		return (ft_putnbr_hexa(va_arg(*args, unsigned int), c));
	else if (c == 'p')
		return (ft_putptr(va_arg(*args, void *)));
	else if (c == '%')
		return (ft_putchar_len('%'));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		total_len;
	int		res;

	if (!format)
		return (-1);
	total_len = 0;
	va_start(args, format);
	while (*format)
	{
		if (*format == '%' && !*(format + 1))
			break ;
		if (*format == '%')
			res = check_condition(*(++format), &args);
		else
			res = write(1, format, 1);
		if (res == -1)
			break ;
		total_len += res;
		format++;
	}
	va_end(args);
	if (res == -1 || (*format == '%' && !*(format + 1)))
		return (-1);
	return (total_len);
}
