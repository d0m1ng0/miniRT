/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec3_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dverdini <dverdini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:15:06 by dverdini          #+#    #+#             */
/*   Updated: 2026/11/30 19:44:08 by dverdini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

t_vec3	vec_new(double x, double y, double z)
{
	t_vec3	v;

	v.x = x;
	v.y = y;
	v.z = z;
	return (v);
}

t_vec3	vec_add(t_vec3 v, t_vec3 w)
{
	t_vec3	res;

	res.x = v.x + w.x;
	res.y = v.y + w.y;
	res.z = v.z + w.z;
	return (res);
}

t_vec3	vec_sub(t_vec3 v, t_vec3 w)
{
	t_vec3	res;

	res.x = v.x - w.x;
	res.y = v.y - w.y;
	res.z = v.z - w.z;
	return (res);
}

t_vec3	vec_scale(t_vec3 v, double c)
{
	t_vec3	res;

	res.x = v.x * c;
	res.y = v.y * c;
	res.z = v.z * c;
	return (res);
}
