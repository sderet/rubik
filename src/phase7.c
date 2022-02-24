/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase5.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/14 14:21:07 by sderet            #+#    #+#             */
/*   Updated: 2022/01/14 20:44:08 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

int		is_phase_7_done(t_cube *rubik)
{
	int	i;
	int j;

	i = 0;
	while (i < 6)
	{
		j = 0;
		while (j < 9)
		{
			if (rubik->cube[i][j] != i)
				return (FALSE);
			j++;
		}
		i++;
	}
}

void			phase_7_turns(t_cube *rubik, int i)
{
}

void			solve_phase_7(t_cube *rubik)
{
	int i = 0;

	while (!is_phase_7_done(rubik) && i++ < 5)
	{
		position_back_corners(rubik);
		print_cube(rubik->cube);
		print_moves(rubik);
	}
	if (is_phase_7_done(rubik))
		ft_putstr("phase 7 done\n");
	else
	{
		ft_putstr("phase 7 not done lol\n");
		exit(EXIT_FAILURE);
	}
}
