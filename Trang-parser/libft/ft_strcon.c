/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcon.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 17:25:32 by thi-ming          #+#    #+#             */
/*   Updated: 2026/10/20 18:07:02 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strcon(char *des, char *src)
{
	char 	*res;
	int	len1;
	int	len2;

	len1 = ft_strlen(des);
	len2 = ft_strlen(src);	
	res = ft_realloc(des, len2);
	if (res == NULL)
		return (NULL);
	ft_strcpy(&res[len1], src);	
	return (res);
}




	
