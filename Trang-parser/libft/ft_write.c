/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_write.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 17:26:31 by thi-ming          #+#    #+#             */
/*   Updated: 2026/10/16 17:28:11 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

void	ft_write(char *str)
{
	if (str == NULL)
	{
		write(1, "(null)\n", 7);
		return ;
	}
	while (*str != '\0')
	{
		write(1, str, 1);
		str++;
	}
	return ;
}
