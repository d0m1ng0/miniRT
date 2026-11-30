/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_image.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 21:32:49 by thi-ming          #+#    #+#             */
/*   Updated: 2026/11/30 18:00:38 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

t_color	*prep_color(t_color *col)
{
	if (!col)
		return (NULL);
	if (col->r < 0)
		col->r = 0;
	if (col->r > 255)
		col->r = 255;
	if (col->g < 0)
		col->g = 0;
	if (col->g > 255)
		col->g = 255;
	if (col->b < 0)
		col->b = 0;
	if (col->b > 255)
		col->b = 255;
	return (col);
}

int	shift_color(t_color *col)
{
	int	r;
	int	g;
	int	b;

	col = prep_color(col);
	if (col == NULL)
		return (0);
	r = (int)col->r << 16;
	g = (int)col->g << 8;
	b = (int)col->b;
	return (r | g | b);
}

void	lbx_put_pixel(t_img *img, int x, int y, int color)
{
	char	*p;

	if (x < 0 || x >= IMG_WIDTH || y < 0 || y > IMG_HEIGHT)
		return ;
	p = img->ad + (y * img->line_len + x * (img->bppixel / 8));
	*p = color;
	return ;
}

int	lbx_setup(t_img **img)
{
	*img = malloc(sizeof(t_img));
	if (!*img)
		return (0);
	(*img)->mlx = mlx_init();
	if (!(*img)->mlx)
		return (0);
	(*img)->win = mlx_new_window((*img)->mlx, IMG_WIDTH, IMG_HEIGHT, "miniRT");
	if (!(*img)->win)
		return (0);
	(*img)->img = mlx_new_image((*img)->mlx, IMG_WIDTH, IMG_HEIGHT);
	if (!(*img)->img)
		return (0);
	(*img)->ad = mlx_get_data_addr((*img)->img, &(*img)->bppixel,
			&(*img)->line_len, &(*img)->endian);
	if (!(*img)->ad)
		return (0);
	return (1);
}

int	lbx_close_x(void *para)
{
	t_img	*img;

	img = (t_img *)para;
	mlx_destroy_image(img->mlx, img->img);
	mlx_destroy_window(img->mlx, img->win);
	mlx_destroy_display(img->mlx);
	free (img->mlx);
	free (img);
	exit (0);
}

int	lbx_close_esc(int key, void *para)
{
	if (key == 53 || key == 65307)
		lbx_close_x(para);
	return (0);
}

int	lbx_diplay_img(void)
{
	t_img	*img;

	img = NULL;
	lbx_setup(&img);

	test_mlx(img);
	//free_struct_objects();

	mlx_put_image_to_window(img->mlx, img->win, img->img, 0, 0);
	mlx_hook(img->win, 17, 0, (int (*)())(void *)lbx_close_x, img);
	mlx_hook(img->win, 2, 1L << 0, (int (*)())(void *)lbx_close_esc, img);
	mlx_loop(img->mlx);
	return (1);
}
/*
void	test_mlx(t_img *img)
{
	int	x;
	int	y;
	int	color;

	if (!img)
		return ;

	t_color	*col;
	col = malloc(sizeof(t_color));
	col->r = -25;
	col->g = 255;
	col->b = 64;
	y = 0;
	color = shift_color(col);
	free (col);
	//printf("%x\n", color);
	while (y < IMG_HEIGHT)
	{
		x = 0;
		while (x < IMG_WIDTH)
		{
			lbx_put_pixel(img, x, y, color);
			x++;
		}
		y++;
	}
	//ft_write("done\n");
	return ;
}

color = 0x000000FF;

*/
