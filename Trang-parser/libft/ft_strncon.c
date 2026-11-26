/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncon.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 18:31:50 by thi-ming          #+#    #+#             */
/*   Updated: 2026/10/20 18:32:00 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strncon(char *des, char *src, int n)
{
	char 	*res;
	int	len;
	int	i;

	len = ft_strlen(des);	
	res = ft_realloc(des, n);
	if (res == NULL)
		return (NULL);
    i = 0;
    while (i < n && src[i] != '\0')
    {
        res[len + i] = src[i];
        i++;
    }
	res[len + i] = '\0';
	return (res);
}
