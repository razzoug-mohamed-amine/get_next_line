/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazzoug <mrazzoug@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 13:06:56 by mrazzoug          #+#    #+#             */
/*   Updated: 2026/11/27 15:24:37 by mrazzoug         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	add_node(t_list **lst, char *buffer)
{
	t_list	*new_node;
	t_list	*tmp;

	new_node = malloc(sizeof(t_list));
	if (!new_node)
	{
		lst_clear(lst);
		return (-1);
	}
	new_node->buff = buffer;
	new_node->next = NULL;
	if (!*lst)
	{
		*lst = new_node;
		return (1);
	}
	tmp = *lst;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new_node;
	return (1);
}

int	read_chunk(t_list **lst, int fd)
{
	char		*buffer;
	long		ret;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (-1);
	ret = read(fd, buffer, BUFFER_SIZE);
	if (ret <= 0)
	{
		free(buffer);
		return (ret);
	}
	buffer[ret] = '\0';
	if (add_node(lst, buffer) < 0)
	{
		free(buffer);
		return (-1);
	}
	return (ret);
}

int	read_to_list(t_list **lst, int fd)
{
	int		ret;

	while (!ft_found_line(*lst))
	{
		ret = read_chunk(lst, fd);
		if (ret == -1)
		{
			lst_clear(lst);
			return (-1);
		}
		if (ret == 0)
			return (0);
	}
	return (0);
}

char	*build_line(t_list *lst, size_t len)
{
	char	*line;
	size_t	i;

	if (len == 0)
		return (NULL);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	line[len] = '\0';
	len = 0;
	while (lst)
	{
		i = 0;
		while (lst->buff[i])
		{
			line[len] = lst->buff[i];
			if (lst->buff[i] == '\n')
				return (line);
			len++;
			i++;
		}
		lst = lst->next;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static t_list	*head[FD_MAX];
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || FD_MAX <= 0 || fd > FD_MAX)
		return (NULL);
	if (read_to_list((head + fd), fd) < 0)
		return (NULL);
	line = build_line(head[fd], ft_line_len(head[fd]));
	if (!line)
	{
		lst_clear((head + fd));
		return (NULL);
	}
	save_left_over((head + fd));
	return (line);
}
