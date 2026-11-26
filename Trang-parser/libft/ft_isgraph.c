/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isprint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:13:16 by thi-ming          #+#    #+#             */
/*   Updated: 2026/10/21 18:28:22 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//checks for any printable character except space.

#include "libft.h"

int	ft_isgraph(char c)
{
	if (c > 32 && c < 127)
		return (1);
	return (0);
}
