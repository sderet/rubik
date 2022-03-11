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

int				is_phase_7_done(t_cube *rubik)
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

int				is_face_done(t_cube *rubik, int face)
{
	int i;

	i = 0;
	while (i < 9)
	{
		if (rubik->cube[face][i] != face)
			return (FALSE);
		i++;
	}
	return (TRUE);
}

void			phase7_turns(t_cube *rubik, int i)
{
	int	sides[4] = {R, D, L, U};

	add_move_by_side_number(rubik, sides[i], -1);
	add_move_by_side_number(rubik, F, -1);
	add_move_by_side_number(rubik, sides[i], 1);
	add_move_by_side_number(rubik, F, 1);
}

void			turn_back_corners(t_cube *rubik)
{
	int cubies[4] = {UP_LEFT, DOWN_LEFT, DOWN_RIGHT, UP_RIGHT};
	int i;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[B][cubies[i]] != B)
		{
			while (!is_face_done(rubik, B))
			{
				while (rubik->cube[B][cubies[i]] != B)
					phase7_turns(rubik, i);
				while (rubik->cube[B][cubies[i]] == B && !is_face_done(rubik, B))
					add_move_by_side_number(rubik, B, 1);
			}
			return ;
		}
		i++;
	}
}

void			solve_phase_7(t_cube *rubik)
{
	turn_back_corners(rubik);
	while (!is_phase_7_done(rubik))
	{
		add_move_by_side_number(rubik, B, 1);
	}
	if (!is_phase_7_done(rubik))
	{
		ft_putstr("phase 7 not done lol\n");
		exit(EXIT_FAILURE);
	}
}
