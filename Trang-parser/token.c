/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 18:14:36 by thi-ming          #+#    #+#             */
/*   Updated: 2026/11/10 19:20:27 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	empty_line(char **line)
{
	int	i;

	i = 0;
	while (*line && (*line)[i] != '\0' && (*line)[i] != '#')
	{
		if (ft_isgraph((*line)[i]))
			return (0);
		i++;
	}
	if (*line)
	{
		free(*line);
		*line = NULL;
	}
	return (1);
}

int	count_token(char *line)
{
	int	count;

	count = 0;
	while (*line != '\0')
	{
		if (ft_isgraph(*line) && ((ft_isspace(*(line + 1))
					|| *(line + 1) == '\0')))
			count++;
		line++;
	}
	return (count);
}

int	copy_token(char **des, char *src, char *line, t_token *tok)
{
	int	count;

	count = 0;
	while (ft_isgraph(src[count]))
		count++;
	*des = ft_strndup(src, count);
	if (*des == NULL)
		ft_exit_rd(0, line, tok, NULL);
	return (count);
}

char	**split_line(char *line, t_token *tok, int count, int *type)
{
	char	**raw_tok;
	int		i;

	raw_tok = malloc(sizeof(char *) * (count + 1));
	if (raw_tok == NULL)
		ft_exit_rd(type[6], line, tok, NULL);
	raw_tok[count] = NULL;
	i = 0;
	count = 0;
	while (line[i] != '\0')
	{
		if (ft_isgraph(line[i]))
		{
			i = i + copy_token(&raw_tok[count], &line[i], line, tok);
			count++;
		}
		else
			i++;
	}
	return (raw_tok);
}

int	check_raw_set(char *raw_tok, int *comma, int *dot)
{
	if (ft_isdigit(*raw_tok) && *(raw_tok + 1) == '-')
		return (0);
	if (*raw_tok == '.' || *raw_tok == '-')
	{
		if (!ft_isdigit(*(raw_tok + 1)))
			return (0);
		if (*raw_tok == '.')
			(*dot)++;
	}
	if (*raw_tok == ',')
	{
		if (!ft_isdigit(*(raw_tok + 1)) && *(raw_tok + 1) != '-')
			return (0);
		(*comma)++;
		*dot = 0;
	}
	return (1);
}

int	check_raw_coordinate(char *raw_tok)
{
	int	comma;
	int	dot;

	if (!ft_isdigit(*raw_tok) && *raw_tok != '-')
		return (0);
	comma = 0;
	dot = 0;
	while (*raw_tok != '\0')
	{
		if (!ft_isdigit(*raw_tok) && *raw_tok != ','
			&& *raw_tok != '.' && *raw_tok != '-')
			return (0);
		if (!check_raw_set(raw_tok, &comma, &dot))
			return (0);
		if (dot > 1)
			return (0);
		raw_tok++;
	}
	if (comma != 2)
		return (0);
	return (1);
}

int	check_raw_color(char *raw_tok)
{
	int	comma;

	if (!raw_tok || !ft_isdigit(*raw_tok))
		return (0);
	comma = 0;
	while (*raw_tok != '\0')
	{
		if (!ft_isdigit(*raw_tok) && *raw_tok != ',')
			return (0);
		if (*raw_tok == ',')
		{
			if (!ft_isdigit(*(raw_tok + 1)))
				return (0);
			comma++;
		}
		raw_tok++;
	}
	if (comma != 2)
		return (0);
	return (1);
}

int	check_raw_number(char *raw_tok)
{
	int	dot;

	if (!ft_isdigit(*raw_tok))
		return (0);
	dot = 0;
	while (*raw_tok != '\0')
	{
		if (!ft_isdigit(*raw_tok) && *raw_tok != '.')
			return (0);
		if (*raw_tok == '.')
		{
			if (!ft_isdigit(*(raw_tok + 1)))
				return (0);
			dot++;
		}
		raw_tok++;
	}
	if (dot > 1)
		return (0);
	return (1);
}

int	check_ambient(char **raw_tok, int *type)
{
	if (!raw_tok || !raw_tok[0] || !ft_strcmp(raw_tok[0], "A"))
		return (0);
	type[0]++;
	if (type[0] > 1)
		return (0);
	if (!raw_tok[1] || !raw_tok[2] || raw_tok[3] != NULL)
		return (0);
	if (!check_raw_number(raw_tok[1]))
		return (0);
	if (!check_raw_color(raw_tok[2]))
		return (0);
	return (1);
}

int	check_camera(char **raw_tok, int *type)
{
	if (!raw_tok || !raw_tok[0] || !ft_strcmp(raw_tok[0], "C"))
		return (0);
	type[1]++;
	if (type[1] > 1)
		return (0);
	if (!raw_tok[1] || !raw_tok[2] || !raw_tok[3] || raw_tok[4] != NULL)
		return (0);
	if (!check_raw_coordinate(raw_tok[1]) || !check_raw_coordinate(raw_tok[2]))
		return (0);
	if (!check_raw_number(raw_tok[3]))
		return (0);
	return (1);
}

int	check_light(char **raw_tok, int *type)
{
	if (!raw_tok || !raw_tok[0] || !ft_strcmp(raw_tok[0], "L"))
		return (0);
	type[2]++;
	if (type[2] > 1)
		return (0);
	if (!raw_tok[1] || !raw_tok[2] || !raw_tok[3] || raw_tok[4] != NULL)
		return (0);
	if (!check_raw_coordinate(raw_tok[1]))
		return (0);
	if (!check_raw_number(raw_tok[2]))
		return (0);
	if (!check_raw_color(raw_tok[3]))
		return (0);
	return (1);
}

int	check_sphere(char **raw_tok, int *type)
{
	if (!raw_tok || !raw_tok[0] || !ft_strcmp(raw_tok[0], "sp"))
		return (0);
	type[3]++;
	if (!raw_tok[1] || !raw_tok[2] || !raw_tok[3] || raw_tok[4] != NULL)
		return (0);
	if (!check_raw_coordinate(raw_tok[1]))
		return (0);
	if (!check_raw_number(raw_tok[2]))
		return (0);
	if (!check_raw_color(raw_tok[3]))
		return (0);
	return (1);
}

int	check_plane(char **raw_tok, int *type)
{
	if (!raw_tok || !raw_tok[0] || !ft_strcmp(raw_tok[0], "pl"))
		return (0);
	type[4]++;
	if (!raw_tok[1] || !raw_tok[2] || !raw_tok[3] || raw_tok[4] != NULL)
		return (0);
	if (!check_raw_coordinate(raw_tok[1]) || !check_raw_coordinate(raw_tok[2]))
		return (0);
	if (!check_raw_color(raw_tok[3]))
		return (0);
	return (1);
}

int	check_cylinder(char **raw_tok, int *type)
{
	if (!raw_tok || !raw_tok[0] || !ft_strcmp(raw_tok[0], "cy"))
		return (0);
	type[5]++;
	if (!raw_tok[1] || !raw_tok[2] || !raw_tok[3] || !raw_tok[4]
		|| !raw_tok[5] || raw_tok[6] != NULL)
		return (0);
	if (!check_raw_coordinate(raw_tok[1]) || !check_raw_coordinate(raw_tok[2]))
		return (0);
	if (!check_raw_number(raw_tok[3]) || !check_raw_number(raw_tok[4]))
		return (0);
	if (!check_raw_color(raw_tok[5]))
		return (0);
	return (1);
}

void	check_raw_tok(char **raw_tok, char *line, t_token *tok, int *type)
{
	if (check_ambient(raw_tok, type))
		return ;
	if (check_camera(raw_tok, type))
		return ;
	if (check_light(raw_tok, type))
		return ;
	if (check_sphere(raw_tok, type))
		return ;
	if (check_plane(raw_tok, type))
		return ;
	if (check_cylinder(raw_tok, type))
		return ;
	ft_exit_rd(type[6], line, tok, "invalid input\n");
}

t_token	*malloc_t_token(char *line, t_token *tok, char **raw_tok, int *type)
{
	t_token	*new;

	new = malloc(sizeof(t_token));
	if (new == NULL)
		ft_exit_rd(type[6], line, tok, NULL);
	new->token = raw_tok;
	if (tok == NULL)
	{
		new->next = NULL;
		return (new);
	}
	new->next = tok;
	return (new);
}

void	make_token(char **line, t_token **tok, int *type)
{
	char	**raw_tok;
	int		count;

	if (empty_line(line))
		return ;
	raw_tok = NULL;
	count = count_token(*line);
	raw_tok = split_line(*line, *tok, count, type);
	*tok = malloc_t_token(*line, *tok, raw_tok, type);
	check_raw_tok(raw_tok, *line, *tok, type);
	free(*line);
	*line = NULL;
	return ;
}
/*


*/
