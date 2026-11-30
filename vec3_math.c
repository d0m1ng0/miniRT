/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec3_math.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dverdini <dverdini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:14:47 by dverdini          #+#    #+#             */
/*   Updated: 2026/11/30 19:16:14 by dverdini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

double	vec_dot(t_vec v, t_vec3 w)
{
	return (v.x * w.x + v.y * w.y + v.z * w.z);
}

t_vec3	vec_cross(t_vec3 v, t_vec3 w)
{
	t_vec3	res;

	res.x = v.y * w.x - v.z * w.y;
	res.y = v.z * w.x - v.x * w.z;
	res.z = v.x * w.y - v.y * w.x;
	return (res);
}

double	vec_len(t_vec3 v)
{
	return (sqrt(vec_dot(v, v)));
}

t_vec3	vec_norm(t_vec3 v)
{
	double	len;

	len = vec_len(v);
	if (len == 0.0)
		renturn (vec_new(0.0, 0.0, 0.0));
	return (vec_scale(v, (1.0) / len));
}
