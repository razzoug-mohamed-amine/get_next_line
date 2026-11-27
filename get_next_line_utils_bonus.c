/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazzoug <mrazzoug@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 14:45:23 by mrazzoug          #+#    #+#             */
/*   Updated: 2026/11/26 18:25:29 by mrazzoug         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_line_len(t_list *lst)
{
	size_t	i;
	size_t	count;

	count = 0;
	while (lst)
	{
		i = 0;
		while (lst->buff[i] != '\0')
		{
			count++;
			if (lst->buff[i] == '\n')
				return (count);
			i++;
		}
		lst = lst->next;
	}
	return (count);
}

char	*ft_strdup(char *str)
{
	size_t	len;
	char	*left_over;

	len = 0;
	while (str[len])
		len++;
	left_over = malloc(len + 1);
	if (!left_over)
		return (NULL);
	len = 0;
	while (str[len])
	{
		left_over[len] = str[len];
		len++;
	}
	left_over[len] = '\0';
	return (left_over);
}

char	*ft_found_line(t_list *lst)
{
	size_t	i;

	i = 0;
	while (lst)
	{
		i = 0;
		while (lst->buff[i] != '\0')
		{
			if (lst->buff[i] == '\n')
				return (lst->buff + i + 1);
			i++;
		}
		lst = lst->next;
	}
	return (NULL);
}

void	save_left_over(t_list **head)
{
	char	*pt_left_over;
	char	*left_over;

	pt_left_over = ft_found_line(*head);
	if (pt_left_over == NULL || *pt_left_over == '\0')
	{
		lst_clear(head);
		return ;
	}
	left_over = ft_strdup(pt_left_over);
	lst_clear(head);
	if (!left_over)
		return ;
	if (add_node(head, left_over) < 0)
	{
		free(left_over);
		return ;
	}
}

void	lst_clear(t_list **head)
{
	t_list	*tmp;

	if (*head == NULL)
		return ;
	tmp = (*head);
	while (tmp)
	{
		tmp = (*head)->next;
		free((*head)->buff);
		free((*head));
		(*head) = tmp;
	}
}
