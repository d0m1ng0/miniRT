/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strndup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 18:49:34 by thi-ming          #+#    #+#             */
/*   Updated: 2026/10/22 18:55:07 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strndup(char *src, int n)
{
	char *des;

	des = malloc(sizeof(char) * (n + 1));
	if (des == NULL)
		return (NULL);
	ft_strncpy(des, src, n);
	des[n] = '\0'; 
	return (des);
}	
