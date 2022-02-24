/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase7.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/14 14:21:07 by sderet            #+#    #+#             */
/*   Updated: 2022/02/24 17:48:38 by sderet           ###   ########.fr       */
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
	return (TRUE);
}


void			turn_back_corners(t_cube *rubik)
{
	int	sides[4] = {R, D, L, U};
	int cubies[8] = {UP_LEFT, UP_RIGHT,
					DOWN_LEFT, DOWN_RIGHT,
					DOWN_RIGHT, DOWN_LEFT,
					UP_RIGHT, UP_LEFT};
	int i;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[B][cubies[i * 2]] != B)
		{
			while (rubik->cube[B][cubies[i * 2]] != B)
				phase7_turns(rubik, i);
			return ;
		}
		i++;
	}
	while (!is_phase_7_done(rubik) && i++ < 15)
		phase7_turns(rubik, 0);
}

void			solve_phase_7(t_cube *rubik)
{
	int i = 0;

	while (!is_phase_7_done(rubik) && i++ < 1)
	{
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
