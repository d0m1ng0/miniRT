/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 19:07:59 by thi-ming          #+#    #+#             */
/*   Updated: 2026/10/30 17:30:21 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"
#include <stdio.h>

void	ft_print_array(char **ar)
{
	if (ar == NULL)
		ft_write("(null)\n");	
	while (*ar != NULL)
	{
		ft_write(*ar);
		ft_write("\n");
		ar++;
	}
	return ;
}

void	ft_print_token(t_token *tok)
{
	if (tok == NULL)
	{
		ft_write("(null)\n");
		return ;
	}
	ft_write ("Token:\n");
	while (tok != NULL)
	{
		ft_print_array(tok->token);
		ft_write("\n");
		tok = tok->next;
	}
	return ;
}

void	print_ambient(t_ambient *amb)
{
	if (amb != NULL)
	{
		printf("Ambient: \n");
		printf("	%f		%f,%f,%f\n", amb->ratio, amb->col.r, amb->col.g, amb->col.b);
	}
	return ;
}

void	print_camera(t_camera *cam)
{
	if (cam != NULL)
	{
		printf("Camera: \n");
		printf("	%f,%f,%f		%f,%f,%f		%f\n", cam->view.x, cam->view.y,
			 cam->view.z, cam->vec.x, cam->vec.y, cam->vec.z, cam->fov);
	}
	return ;
}

void	print_light(t_light *light)
{
	if (light != NULL)
	{
		printf("Light: \n");
		printf("	%f,%f,%f		%f		%f,%f,%f\n", light->view.x, light->view.y, light->view.z,
			light->ratio, light->col.r, light->col.g, light->col.b);
	}
	return ;
}

void	print_sphere(t_sphere *sphe)
{
	while (sphe != NULL)
	{
		printf("Sphere:\n");
		printf("	%f,%f,%f		%f		%f,%f,%f\n", sphe->view.x, sphe->view.y, sphe->view.z,
			sphe->diameter, sphe->col.r, sphe->col.g, sphe->col.b);
		sphe = sphe->next;
	}
	return ;
}

void	print_plane(t_plane *plan)
{
	while (plan != NULL)
	{
		printf("Plane:\n");
		printf("	%f,%f,%f		%f,%f,%f		%f,%f,%f\n", plan->view.x, plan->view.y, plan->view.z
			, plan->vec.x, plan->vec.y, plan->vec.z, plan->col.r, plan->col.g, plan->col.b);
		plan = plan->next;
	}
	return ;
}

void	print_cylin(t_cylin *cy)
{
	while (cy != NULL)
	{
		printf("Cylinder:\n");
		printf("	%f,%f,%f		%f,%f,%f		%f		%f		%f,%f,%f\n", cy->view.x, cy->view.y, cy->view.z,
			cy->vec.x, cy->vec.y, cy->vec.z, cy->diameter, cy->height, cy->col.r, cy->col.g, cy->col.b);
		cy = cy->next;
	}
	return ;
}

void	ft_print_object(t_object *obj)
{
	print_ambient(obj->a);
	print_camera(obj->c);
	print_light(obj->l);
	print_sphere(obj->sp);
	print_plane(obj->pl);
	print_cylin(obj->cy);
	return ;
}
