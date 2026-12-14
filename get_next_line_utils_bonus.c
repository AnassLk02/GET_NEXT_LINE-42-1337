/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anel-kam <anel-kam@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:27:20 by anel-kam          #+#    #+#             */
/*   Updated: 2026/12/11 17:43:01 by anel-kam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

ssize_t	new_line_checker(t_list *node)
{
	int	index;

	while (node)
	{
		index = 0;
		while (node->readed_bytes[index])
		{
			if (node->readed_bytes[index] == '\n')
				return (1);
			index++;
		}
		node = node->next;
	}
	return (0);
}

ssize_t	line_len(t_list	*head)
{
	int	len;
	int	index;

	len = 0;
	while (head)
	{
		index = 0;
		while (head->readed_bytes[index])
		{
			len++;
			if (head->readed_bytes[index] == '\n')
				return (len);
			index++;
		}
		head = head->next;
	}
	return (len);
}

void	trim_node(t_list **head, int index)
{
	int		tracker;
	t_list	*tmp_node;

	tracker = 0;
	if ((*head)->readed_bytes[index])
	{
		while ((*head)->readed_bytes[index])
			(*head)->readed_bytes[tracker++] = (*head)->readed_bytes[index++];
		(*head)->readed_bytes[tracker] = '\0';
		return ;
	}
	tmp_node = ((*head)->next);
	free((*head)->readed_bytes);
	free (*head);
	*head = tmp_node;
}

char	*extract_line(t_list **head)
{
	char		*required_line;
	ssize_t		len;
	int			index;
	int			j;

	j = 0;
	index = 0;
	len = line_len(*head);
	if (len == 0)
		return (NULL);
	required_line = malloc(len + 1);
	if (!required_line)
		return (clear(head), NULL);
	while (*head && j < len)
	{
		index = 0;
		while ((*head)->readed_bytes[index] && j < len)
			required_line[j++] = (*head)->readed_bytes[index++];
		trim_node(head, index);
	}
	required_line[j] = '\0';
	return (required_line);
}
