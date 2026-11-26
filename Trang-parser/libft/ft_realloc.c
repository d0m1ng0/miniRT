/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_realloc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 18:07:17 by thi-ming          #+#    #+#             */
/*   Updated: 2026/10/20 18:12:44 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

char	*ft_realloc(char *s, int n)
{
	char	*res;
	int	len;

	len = 0;
	if (s != NULL)
		len = ft_strlen(s);
	res = malloc(sizeof(char) * (len + n + 1));
	if (res == NULL)
	{
		if (s != NULL)
			free(s);
		return (NULL);
	}
	if (s != NULL)
	{
		ft_strcpy(res, s);
		free(s);		
	}
	return (res);
}
