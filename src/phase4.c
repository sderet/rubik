/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase4.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/14 14:21:07 by sderet            #+#    #+#             */
/*   Updated: 2022/01/14 20:44:07 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

int		is_phase_4_done(char cube[6][9])
{
	if (is_phase_3_done(cube) == TRUE &&
			cube[B][UP] == B && cube[B][MIDDLE_LEFT] == B &&
			cube[B][MIDDLE_RIGHT] == B && cube[B][DOWN] == B)
			return (TRUE);
	return (FALSE);
}

static void		make_cross(t_cube *rubik)
{
	if (rubik->cube[B][UP] != B && rubik->cube[B][DOWN] != B)
	{
		add_move_by_side_number(rubik, D, 1);
		add_move_by_side_number(rubik, L, 1);
		add_move_by_side_number(rubik, B, 1);
		add_move_by_side_number(rubik, L, -1);
		add_move_by_side_number(rubik, B, -1);
		add_move_by_side_number(rubik, D, -1);
	}
	else if (rubik->cube[B][DOWN] == B || rubik->cube[B][MIDDLE_LEFT] != B)
	{
		add_move_by_side_number(rubik, B, 1);
	}
	else
	{
		add_move_by_side_number(rubik, D, 1);
		add_move_by_side_number(rubik, B, 1);
		add_move_by_side_number(rubik, L, 1);
		add_move_by_side_number(rubik, B, -1);
		add_move_by_side_number(rubik, L, -1);
		add_move_by_side_number(rubik, D, -1);
	}
}

void			solve_phase_4(t_cube *rubik)
{
	int i = 0;

	while (!is_phase_4_done(rubik->cube) && i++ < 10)
	{
		make_cross(rubik);
		print_cube(rubik->cube);
		print_moves(rubik);
	}
	if (is_phase_4_done(rubik->cube))
		ft_putstr("phase 4 done\n");
	else
	{
		ft_putstr("phase 4 not done lol\n");
		exit(EXIT_FAILURE);
	}
}
