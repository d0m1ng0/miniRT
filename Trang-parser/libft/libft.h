/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 18:59:51 by thi-ming          #+#    #+#             */
/*   Updated: 2026/10/20 19:00:17 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H
# include <stdlib.h>

double	ft_atof(char *s, int len);
int	    ft_isdigit(char c);
int	    ft_isgraph(char c);
int	    ft_isspace(char c);
char	*ft_realloc(char *s, int n);
int	    ft_strcmp(char *s1, char *s2);
char	*ft_strcon(char *des, char *src);
char	*ft_strcpy(char *des, char *src);
int 	ft_strlen(char *s);
int 	ft_strline(char *str);
char	*ft_strncon(char *des, char *src, int n);
char	*ft_strncpy(char *des, char *src, int n);
char	*ft_strndup(char *src, int n);
void	ft_write(char *str);

#endif
