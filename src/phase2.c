/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/03 20:21:47 by sderet            #+#    #+#             */
/*   Updated: 2021/12/10 20:51:25 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

static int		is_phase_2_done(char cube[6][9])
{
	int i;

	i = 0;
	while (i++ < 9)
		if (cube[F][i] != F)
			return (FALSE);
    return (cube[U][DOWN_LEFT] == U &&
            cube[U][DOWN] == U &&
            cube[U][DOWN_RIGHT] == U &&
            cube[D][UP_LEFT] == D &&
            cube[D][UP] == D &&
            cube[D][UP_RIGHT] == D &&
            cube[L][MIDDLE_RIGHT] == L &&
            cube[L][DOWN_RIGHT] == L &&
            cube[L][UP_RIGHT] == L &&
            cube[R][UP_LEFT] == R &&
            cube[R][MIDDLE_LEFT] == R &&
            cube[R][DOWN_LEFT] == R);
}

void			align_back_cubie(t_cube *rubik, int j)
{
	int i;
	int	back_cubies[4] = {UP_LEFT, UP_RIGHT, DOWN_RIGHT, DOWN_LEFT};
	int	adjacent[8] = {R, UP_RIGHT, U, UP_LEFT, L, DOWN_LEFT, D, DOWN_RIGHT};
	int movement;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[B][back_cubies[i]] == F)
		{
			if (rubik->cube[adjacent[i * 2]][adjacent[(i * 2) + 1]])
			{
				movement = - 1 - get_turn_direction(adjacent[i * 2],
					rubik->cube[adjacent[i * 2]][adjacent[(i * 2) + 1]],
					rubik->fb_order);
				j = get_position_turned(adjacent[i * 2], - movement, rubik->fb_order);
				add_move_by_side_number(rubik, B, movement);
				add_move_by_side_number(rubik, j, 2);
				add_move_by_side_number(rubik, B, 1);
				add_move_by_side_number(rubik, j, 2);
				add_move_by_side_number(rubik, B, -1);
				add_move_by_side_number(rubik, j, 2);
				return ;
			}
		}
		i++;
	}
}

void			solve_phase_2(t_cube *rubik)
{
	int i = 0;
	
	while (!is_phase_2_done(rubik->cube) && i++ < 5)
	{
		align_back_cubie(rubik, 0);
		print_cube(rubik->cube);
		print_moves(rubik);
	}
}