/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: philiphimmeroder <philiphimmeroder@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 15:47:42 by jhimmero          #+#    #+#             */
/*   Updated: 2026/05/18 17:55:21 by jhimmero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdint.h>

int	ft_printf(const char *format, ...);
int	ft_putchar_len(char c);
int	ft_putstr_len(char *s);
int	ft_putnbr_len(int n);
int	ft_putunsignednbr_len(unsigned int n);
int	ft_putnbr_hexa(uintptr_t n, char format);
int	ft_putptr(void *ptr);
int	check_condition(char c, va_list *args);

#endif
