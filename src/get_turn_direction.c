/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_turn_direction.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/09 16:05:14 by sderet            #+#    #+#             */
/*   Updated: 2022/01/14 20:31:57 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

int				get_turn_direction(int origin, int destination, int order[4])
{
	int i;
	int tmpo;
	int tmpd;

	i = 0;
	while (i < 4)
	{
		if (order[i] == origin)
			tmpo = i;
		if (order[i] == destination)
			tmpd = i;
		i++;
	}
	return (tmpd - tmpo);
}

int				get_position_turned(int origin, int how_many, int order[4])
{
	int i;
	int tmppos;

	i = -1;
	tmppos = -1;
	while (++i < 4 && tmppos == -1)
		if (order[i] == origin)
			tmppos = i;
	tmppos = tmppos + how_many;
	if (tmppos < 0)
		tmppos += 4;
	if (tmppos > 3)
		tmppos -= 4;
	return (order[tmppos]);
}
