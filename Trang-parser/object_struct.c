/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   object_struct.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:12:52 by thi-ming          #+#    #+#             */
/*   Updated: 2026/11/10 19:24:59 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	number_length(char *s)
{
	int	len;

	len = 0;
	while (s && *s != ',' && *s != '\0')
	{
		s++;
		len++;
	}
	return (len);
}

int	convert_number(double *des, char *s)
{
	int	len;

	len = number_length(s);
	*des = ft_atof(s, len);
	len = len + 1;
	return (len);
}

int	check_3d_vector(t_coordinate vec)
{
	if (vec.x < -1 || vec.x > 1)
		return (0);
	if (vec.y < -1 || vec.y > 1)
		return (0);
	if (vec.z < -1 || vec.z > 1)
		return (0);
	return (1);
}

void	convert_coordinate(t_coordinate *co, char *s)
{
	s = s + convert_number(&(co->x), s);
	s = s + convert_number(&(co->y), s);
	s = s + convert_number(&(co->z), s);
	return ;
}

int	convert_color(t_color *col, char *s)
{
	s = s + convert_number(&(col->r), s);
	s = s + convert_number(&(col->g), s);
	s = s + convert_number(&(col->b), s);
	if (col->r > 255 || col->g > 255 || col->b > 255)
		return (0);
	return (1);
}

t_object	*malloc_ambient(t_object *obj, t_token *tok)
{
	obj->a = malloc(sizeof(t_ambient));
	if (obj->a == NULL)
		return (obj);
	convert_number(&(obj->a->ratio), tok->token[1]);
	return (obj);
}

t_object	*malloc_camera(t_object *obj, t_token *tok)
{
	obj->c = malloc(sizeof(t_camera));
	if (obj->c == NULL)
		return (obj);
	convert_coordinate(&(obj->c->view), tok->token[1]);
	convert_coordinate(&(obj->c->vec), tok->token[2]);
	convert_number(&(obj->c->fov), tok->token[3]);
	return (obj);
}

t_object	*malloc_light(t_object *obj, t_token *tok)
{
	obj->l = malloc(sizeof(t_light));
	if (obj->l == NULL)
		return (obj);
	convert_coordinate(&(obj->l->view), tok->token[1]);
	convert_number(&(obj->l->ratio), tok->token[2]);
	return (obj);
}

t_object	*malloc_sphere(t_object *obj, t_token *tok)
{
	t_sphere	*new;

	new = malloc(sizeof(t_sphere));
	if (new == NULL)
	{
		free_sphere(&(obj->sp));
		return (obj);
	}
	new->next = obj->sp;
	obj->sp = new;
	convert_coordinate(&(new->view), tok->token[1]);
	convert_number(&(new->diameter), tok->token[2]);
	return (obj);
}

t_object	*malloc_plane(t_object *obj, t_token *tok)
{
	t_plane	*new;

	new = malloc(sizeof(t_plane));
	if (new == NULL)
	{
		free_plane(&(obj->pl));
		return (obj);
	}
	new->next = obj->pl;
	obj->pl = new;
	convert_coordinate(&(new->view), tok->token[1]);
	convert_coordinate(&(new->vec), tok->token[2]);
	return (obj);
}

t_object	*malloc_cylinder(t_object *obj, t_token *tok)
{
	t_cylin	*new;

	new = malloc(sizeof(t_cylin));
	if (new == NULL)
	{
		free_cylinder(&(obj->cy));
		return (obj);
	}
	new->next = obj->cy;
	obj->cy = new;
	convert_coordinate(&(new->view), tok->token[1]);
	convert_coordinate(&(new->vec), tok->token[2]);
	convert_number(&(new->diameter), tok->token[3]);
	convert_number(&(new->height), tok->token[4]);
	return (obj);
}

void	make_ambient(t_object *obj, t_token *tmp, t_token *tok)
{
	if (ft_strcmp(tmp->token[0], "A"))
	{
		malloc_ambient(obj, tmp);
		if (obj->a == NULL)
			ft_exit_tok(tok, obj, NULL);
		if (obj->a->ratio < 0 || obj->a->ratio > 1)
			ft_exit_tok(tok, obj, "invalid ambient ratio input\n");
		if (!convert_color(&(obj->a->col), tmp->token[2]))
			ft_exit_tok(tok, obj, "invalid ambient colors input\n");
	}
	return ;
}

void	make_camera(t_object *obj, t_token *tmp, t_token *tok)
{
	if (ft_strcmp(tmp->token[0], "C"))
	{
		malloc_camera(obj, tmp);
		if (obj->c == NULL)
			ft_exit_tok(tok, obj, NULL);
		if (obj->c->fov < 0 || obj->c->fov > 180)
			ft_exit_tok(tok, obj, "invalid camera fov input\n");
		if (!check_3d_vector(obj->c->vec))
			ft_exit_tok(tok, obj, "invalid camera 3d vector input\n");
	}
	return ;
}

void	make_light(t_object *obj, t_token *tmp, t_token *tok)
{
	if (ft_strcmp(tmp->token[0], "L"))
	{
		malloc_light(obj, tmp);
		if (obj->l == NULL)
			ft_exit_tok(tok, obj, NULL);
		if (obj->l->ratio < 0 || obj->l->ratio > 1)
			ft_exit_tok(tok, obj, "invalid light ratio input\n");
		if (!convert_color(&(obj->l->col), tmp->token[3]))
			ft_exit_tok(tok, obj, "invalid light colors input\n");
	}
	return ;
}

void	make_sphere(t_object *obj, t_token *tmp, t_token *tok)
{
	if (ft_strcmp(tmp->token[0], "sp"))
	{
		malloc_sphere(obj, tmp);
		if (obj->sp == NULL)
			ft_exit_tok(tok, obj, NULL);
		if (!convert_color(&(obj->sp->col), tmp->token[3]))
			ft_exit_tok(tok, obj, "invalid sphere colors input\n");
	}
	return ;
}

void	make_plane(t_object *obj, t_token *tmp, t_token *tok)
{
	if (ft_strcmp(tmp->token[0], "pl"))
	{
		malloc_plane(obj, tmp);
		if (obj->pl == NULL)
			ft_exit_tok(tok, obj, NULL);
		if (!check_3d_vector(obj->pl->vec))
			ft_exit_tok(tok, obj, "invalid plane 3d vector input\n");
		if (!convert_color(&(obj->pl->col), tmp->token[3]))
			ft_exit_tok(tok, obj, "invalid plane colors input\n");
	}
	return ;
}

void	make_cylinder(t_object *obj, t_token *tmp, t_token *tok)
{
	if (ft_strcmp(tmp->token[0], "cy"))
	{
		malloc_cylinder(obj, tmp);
		if (obj->cy == NULL)
			ft_exit_tok(tok, obj, NULL);
		if (!check_3d_vector(obj->cy->vec))
			ft_exit_tok(tok, obj, "invalid cylinder 3d vector input\n");
		if (!convert_color(&(obj->cy->col), tmp->token[5]))
			ft_exit_tok(tok, obj, "invalid cylinder colors input\n");
	}
	return ;
}

t_object	*malloc_object(t_token *tok)
{
	t_object	*obj;

	obj = malloc(sizeof(t_object));
	if (obj == NULL)
		ft_exit_tok(tok, obj, NULL);
	obj->a = NULL;
	obj->c = NULL;
	obj->l = NULL;
	obj->sp = NULL;
	obj->pl = NULL;
	obj->cy = NULL;
	return (obj);
}

t_object	*make_object(t_token *tok)
{
	t_object	*obj;
	t_token		*tmp;

	obj = malloc_object(tok);
	tmp = tok;
	while (tmp != NULL)
	{
		make_ambient(obj, tmp, tok);
		make_camera(obj, tmp, tok);
		make_light(obj, tmp, tok);
		make_sphere(obj, tmp, tok);
		make_plane(obj, tmp, tok);
		make_cylinder(obj, tmp, tok);
		tmp = tmp->next;
	}
	free_token(&tok);
	return (obj);
}
