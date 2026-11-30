/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniRT.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 18:18:24 by thi-ming          #+#    #+#             */
/*   Updated: 2026/11/30 19:42:52 by dverdini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H
# include "libft/libft.h"

# define BUFFER_SIZE	100

typedef struct	s_token
{
	char **token;
	struct s_token	*next;
}	t_token;

typedef struct	s_coordinate
{
	double	x;
	double	y;
	double	z;
}	t_coordinate;

typedef struct	s_color
{
	double	r;
	double	g;
	double	b;
}	t_color;

/*	---	add vec3 operations	---	*/
# include <math.h>

# define WIN_W 1280
# define WIN_H 720
# define EPSILON 1e-4

typedef t_coordinate	t_vec3;

typedef struct s_ray
{
	t_vec3	orig;
	t_vec3	dir;
}	t_ray;

typedef struct s_hit
{
	double	t;
	t_vec3	point;
	t_vec3	normal;
	t_color	col;
}	t_hit;

	/*vec3 operations, vec3_ops.c*/
t_vec3	vec_new(double x, double y, double z);
t_vec3	vec_add(t_vec3 v, t_vec3 w);
t_vec3	vec_sub(t_vec3 v, t_vec3 w);
t_vec3	vec_scale(t_vec3 c, double v);
	/*vec3 math, vec3_match.c*/
double	vec_dot(t_vec3 v, t_vec3 w);
t_vec3	vec_cross(t_vec3 v, t_vec3 w);
double	vec_len(t_vec3 v);
t_vec3	vec_norm(t_vec3 v);


typedef struct	s_ambient
{
	double	ratio;
	t_color	col;
}	t_ambient;

typedef struct	s_camera
{
	t_coordinate	view;
	t_coordinate	vec;
	double	fov;
}	t_camera;

typedef struct	s_light
{
	t_coordinate	view;
	double	ratio;
	t_color	col;
}	t_light;

typedef struct	s_sphere
{
	t_coordinate	view;
	double	diameter;
	t_color	col;
	struct s_sphere	*next;
}	t_sphere;

typedef struct s_plane
{
	t_coordinate	view;
	t_coordinate	vec;
	t_color	col;
	struct s_plane	*next;
}	t_plane;

typedef struct	s_cylin
{
	t_coordinate	view;
	t_coordinate	vec;
	double	diameter;
	double	height;
	t_color	col;
	struct s_cylin	*next;
}	t_cylin;

typedef struct	s_object
{
	t_ambient	*a;
	t_camera	*c;
	t_light		*l;
	t_sphere	*sp;
	t_plane		*pl;
	t_cylin		*cy;
}	t_object;

//read input -> line
void	check_argc(int argc);
int		open_file(char *file);
char	*read_line(char *line, t_token **tok, char *buf, int *type);
void	read_file(int fd, t_token **tok, int *type);
void	read_input(int argc, char **argv);

//parse line -> token
int		empty_line(char **line);
int		count_token(char *line);
int		copy_token(char **des, char *src, char *line, t_token *tok);
char	**split_line(char *line, t_token *tok, int count, int *type);
t_token	*malloc_t_token(char *line, t_token *tok, char **raw_tok, int *type);
void	make_token(char **line, t_token **tok, int *type);
int		check_raw_set(char *raw_tok, int *comma, int *dot);
int		check_raw_coordinate(char *raw_tok);
int		check_raw_color(char *raw_tok);
int		check_raw_number(char *raw_tok);
int		check_ambient(char **raw_tok, int *type);
int		check_camera(char **raw_tok, int *type);
int		check_light(char **raw_tok, int *type);
int		check_sphere(char **raw_tok, int *type);
int		check_plane(char **raw_tok, int *type);
int		check_cylinder(char **raw_tok, int *type);
void	check_raw_tok(char **raw_tok, char *line, t_token *tok, int *type);

//parsse token -> object struct
int		number_length(char *s);
int		convert_number(double *des, char *s);
void	convert_coordinate(t_coordinate *co, char *s);
int		convert_color(t_color *col, char *s);
t_object	*malloc_ambient(t_object *obj, t_token *tok);
t_object	*malloc_camera(t_object *obj, t_token *tok);
t_object	*malloc_light(t_object *obj, t_token *tok);
t_object	*malloc_sphere(t_object *obj, t_token *tok);
t_object	*malloc_plane(t_object *obj, t_token *tok);
t_object	*malloc_cylinder(t_object *obj, t_token *tok);
void	make_ambient(t_object *obj, t_token *tmp, t_token *tok);
void	make_camera(t_object *obj, t_token *tmp, t_token *tok);
void	make_light(t_object *obj, t_token *tmp, t_token *tok);
void	make_sphere(t_object *obj, t_token *tmp, t_token *tok);
void	make_plane(t_object *obj, t_token *tmp, t_token *tok);
void	make_cylinder(t_object *obj, t_token *tmp, t_token *tok);
t_object	*malloc_object(t_token *tok);
t_object	*make_object(t_token *tok);

//cleaning
void	ft_exit_rd(int fd, char *line, t_token *tok, char *msg);
void	free_array(char **ar);
void	free_token(t_token **tok);

void	ft_exit_tok(t_token *tok, t_object *obj, char *msg);
void	free_ambient(t_ambient **amb);
void	free_camera(t_camera **cam);
void	free_light(t_light **light);
void	free_sphere(t_sphere **sphe);
void	free_plane(t_plane **plan);
void	free_cylinder(t_cylin **cyl);
void	free_object(t_object **obj);

//print functions
void	ft_print_array(char **ar);
void	ft_print_token(t_token *tok);

void	ft_print_object(t_object *obj);
void	print_ambient(t_ambient *amb);
void	print_camera(t_camera *cam);
void	print_light(t_light *light);
void	print_sphere(t_sphere *sphe);
void	print_plane(t_plane *plan);
void	print_cylin(t_cylin *cy);

#endif
