/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atof.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 17:07:37 by thi-ming          #+#    #+#             */
/*   Updated: 2026/11/06 17:55:13 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

double	ft_atof(char *s, int len)
{
	int	i;	
	double	v;
	double	div;

	i = 0;
	v = 0;	
	if (s[i] == '-')
		i++;
	while (i < len && s[i] != '.')
	{
		v = (v * 10) + (s[i] - '0');
		i++;
	}
	i++;
	div = 10;
	while (i < len)
	{
		v = v + (double)(s[i] - '0') / div;
		div = div * 10;
		i++;
	}
	if (s[0] == '-')
		v = v * -1;
	return (v);
}

	
