/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_file_ext_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilel-hla <ilel-hla@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:46:08 by ilel-hla          #+#    #+#             */
/*   Updated: 2025/10/07 19:46:20 by ilel-hla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_file_extension(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (ft_putstr_fd("Error\nfilename too short!\n", 2), 0);
	if (ft_strncmp(&filename[len - 4], ".cub", 4) != 0)
		return (ft_putstr_fd("Error\nMap file must have .cub extension\n", 2), 0);
	return (1);
}
