/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazzoug <mrazzoug@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 13:07:29 by mrazzoug          #+#    #+#             */
/*   Updated: 2026/11/27 15:28:14 by mrazzoug         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

# ifndef FD_MAX
#  define FD_MAX 1048576
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_list
{
	char			*buff;
	struct s_list	*next;
}	t_list;

char	*get_next_line(int fd);
void	lst_clear(t_list **head);
void	save_left_over(t_list **head);
char	*ft_found_line(t_list *lst);
char	*build_line(t_list *lst, size_t len);
int		read_to_list(t_list **lst, int fd);
int		read_chunk(t_list **lst, int fd);
int		add_node(t_list **lst, char *buffer);
size_t	ft_line_len(t_list *lst);
char	*ft_strdup(char *str);

#endif