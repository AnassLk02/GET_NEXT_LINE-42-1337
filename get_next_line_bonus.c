/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anel-kam <anel-kam@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:27:12 by anel-kam          #+#    #+#             */
/*   Updated: 2026/12/12 13:39:14 by anel-kam         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	node_linker(t_list **head, t_list **tail, t_list *node)
{
	if (!*head)
		*head = node;
	else
		(*tail)->next = node;
	*tail = node;
}

void	clear(t_list **head)
{
	t_list	*tmp_head;

	while (*head)
	{
		free ((*head)->readed_bytes);
		tmp_head = (*head)->next;
		free(*head);
		*head = tmp_head;
	}
}

ssize_t	read_and_store(t_list **head, t_list **tail, int fd)
{
	t_list	*node;
	ssize_t	returned_bytes;

	node = malloc(sizeof(t_list));
	if (!node)
		return (-1);
	node->readed_bytes = malloc((size_t)BUFFER_SIZE + 1);
	if (!node->readed_bytes)
		return (free(node), -1);
	returned_bytes = read(fd, node->readed_bytes, BUFFER_SIZE);
	if (returned_bytes <= 0)
		return (free(node->readed_bytes), free(node), returned_bytes);
	node->readed_bytes[returned_bytes] = '\0';
	node->next = NULL;
	node_linker(head, tail, node);
	return (returned_bytes);
}

ssize_t	check_and_fill(t_list **head, t_list **tail, int fd)
{
	ssize_t	bytes_readed;

	if (new_line_checker(*head) == 1)
		return (1);
	while (1)
	{
		bytes_readed = read_and_store(head, tail, fd);
		if (bytes_readed < 0)
			return (-1);
		if (bytes_readed == 0)
			return (0);
		if (new_line_checker(*tail) == 1)
			return (1);
	}
}

char	*get_next_line(int fd)
{
	static t_list	*head[1048576];
	t_list			*tail;
	char			*required_line;

	if (fd < 0 || fd >= 1048576 || BUFFER_SIZE <= 0)
		return (NULL);
	tail = head[fd];
	while (tail && tail->next)
		tail = tail->next;
	if (check_and_fill(&head[fd], &tail, fd) < 0)
		return (clear(&head[fd]), NULL);
	required_line = extract_line(&head[fd]);
	return (required_line);
}
