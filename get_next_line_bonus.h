/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anel-kam <anel-kam@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:27:17 by anel-kam          #+#    #+#             */
/*   Updated: 2026/12/12 13:38:36 by anel-kam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif

typedef struct s_list
{
	char			*readed_bytes;
	struct s_list	*next;
}	t_list;

char	*get_next_line(int fd);
ssize_t	check_and_fill(t_list **head, t_list **tail, int fd);
ssize_t	read_and_store(t_list **head, t_list **tail, int fd);
void	node_linker(t_list **head, t_list **tail, t_list *node);
void	clear(t_list **head);
char	*extract_line(t_list **head);
void	trim_node(t_list **head, int index);
ssize_t	line_len(t_list *head);
ssize_t	new_line_checker(t_list *node);

#endif
