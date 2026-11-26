/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_memory.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 20:24:17 by thi-ming          #+#    #+#             */
/*   Updated: 2026/11/03 18:16:23 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

void	ft_exit_rd(int fd, char *line, t_token *tok, char *msg)
{
	if (fd > 2)
		close(fd);
	if (line)
		free(line);
	if (tok)
		free_token(&tok);
	if (msg)
	{
		ft_write("Error\n");
		ft_write(msg);
	}
	else
	{
		ft_write("Error\n");
		perror("");
	}
	exit(1);
}

void	ft_exit_tok(t_token *tok, t_object *obj, char *msg)
{
	if (tok)
		free_token(&tok);
	if (obj)
		free_object(&obj);
	if (msg)
	{
		ft_write("Error\n");
		ft_write(msg);
	}
	else
	{
		ft_write("Error\n");
		perror("");
	}
	exit(1);
}

void	free_array(char **ar)
{
	char	**tmp;

	tmp = ar;
	while (*ar != NULL)
	{
		free(*ar);
		ar++;
	}
	free(tmp);
	return ;
}

void	free_token(t_token **tok)
{
	t_token	*tmp;

	while (*tok != NULL)
	{
		tmp = (*tok)->next;
		free_array((*tok)->token);
		free(*tok);
		*tok = tmp;
	}
	return ;
}

void	free_ambient(t_ambient **amb)
{
	free (*amb);
	*amb = NULL;
	return ;
}

void	free_camera(t_camera **cam)
{
	free(*cam);
	*cam = NULL;
	return ;
}

void	free_light(t_light **light)
{
	free(*light);
	*light = NULL;
	return ;
}

void	free_sphere(t_sphere **sphe)
{
	t_sphere	*tmp;

	while (*sphe != NULL)
	{
		tmp = (*sphe)->next;
		free(*sphe);
		*sphe = tmp;
	}
	return ;
}

void	free_plane(t_plane **plan)
{
	t_plane	*tmp;

	while (*plan != NULL)
	{
		tmp = (*plan)->next;
		free(*plan);
		*plan = tmp;
	}
	return ;
}

void	free_cylinder(t_cylin **cyl)
{
	t_cylin	*tmp;

	while (*cyl != NULL)
	{
		tmp = (*cyl)->next;
		free(*cyl);
		*cyl = tmp;
	}
	return ;
}

void	free_object(t_object **obj)
{
	free_ambient(&((*obj)->a));
	free_camera(&((*obj)->c));
	free_light(&((*obj)->l));
	free_sphere(&((*obj)->sp));
	free_plane(&((*obj)->pl));
	free_cylinder(&((*obj)->cy));
	free(*obj);
	*obj = NULL;
	return ;
}
