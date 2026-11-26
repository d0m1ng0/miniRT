/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thi-ming <thi-ming@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 17:09:51 by thi-ming          #+#    #+#             */
/*   Updated: 2026/11/10 19:17:24 by thi-ming         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"
#include <unistd.h>
#include <fcntl.h>

void	check_argc(int argc)
{
	if (argc < 2)
		ft_exit_rd(0, NULL, NULL, "no file to open\n");
	if (argc > 2)
		ft_exit_rd(0, NULL, NULL, "too many files to open\n");
}

int	open_file(char *file)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		ft_exit_rd(0, NULL, NULL, "cannot open file\n");
	return (fd);
}

char	*read_line(char *line, t_token **tok, char *buf, int *type)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (buf[i] != '\0')
	{
		count = ft_strline(&buf[i]);
		if (count != -1)
		{
			line = ft_strncon(line, &buf[i], count);
			if (!line)
				ft_exit_rd(type[6], line, *tok, NULL);
			make_token(&line, tok, type);
			i = i + count + 1;
		}
		else
		{
			line = ft_strcon(line, &buf[i]);
			if (!line)
				ft_exit_rd(type[6], line, *tok, NULL);
			break ;
		}
	}
	return (line);
}

void	read_file(int fd, t_token **tok, int *type)
{
	char	buf[BUFFER_SIZE];
	char	*line;
	int		r_count;

	line = NULL;
	while (1)
	{
		r_count = read(fd, buf, BUFFER_SIZE - 1);
		if (r_count == -1)
			ft_exit_rd(type[6], line, *tok, "cannot read file\n");
		if (r_count == 0)
			break ;
		buf[r_count] = '\0';
		line = read_line(line, tok, buf, type);
	}
	make_token(&line, tok, type);
	return ;
}

void	read_input(int argc, char **argv)
{
	int		fd;
	t_token	*tok;
	int		type[7];
	int		i;

	tok = NULL;
	i = 0;
	while (i < 6)
	{
		type[i] = 0;
		i++;
	}
	check_argc(argc);
	fd = open_file(argv[1]);
	type[6] = fd;
	read_file(fd, &tok, type);
	if (type[3] < 1 || type[4] < 1 || type[5] < 1)
		ft_exit_rd(fd, NULL, tok, "invalid input\n");
	close(fd);

	t_object *obj;
	obj = make_object(tok);
	ft_print_object(obj);
	free_object(&obj);
}
/*
printf("r_count:%d\n", r_count);
printf("count = %d\n", count);
printf("buf: %s\n", &buf[i]);
printf("'%s'\n", line);
printf("********\n");
printf("'%s'\n", line);
*/
