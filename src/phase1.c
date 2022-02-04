/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/26 13:45:22 by sderet            #+#    #+#             */
/*   Updated: 2021/12/17 18:10:37 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

static int		is_phase_1_done(char cube[6][9])
{
    return (cube[F][MIDDLE] == cube[F][MIDDLE_LEFT] &&
            cube[F][MIDDLE] == cube[F][MIDDLE_RIGHT] &&
            cube[F][MIDDLE] == cube[F][UP] &&
            cube[F][MIDDLE] == cube[F][DOWN] &&
            cube[U][DOWN] == cube[U][MIDDLE] &&
            cube[D][UP] == cube[D][MIDDLE] &&
            cube[L][MIDDLE_RIGHT] == cube[L][MIDDLE] &&
            cube[R][MIDDLE_LEFT] == cube[R][MIDDLE]);
}

void			align_updown(t_cube *rubik, int i)
{
	int sides[3] = {R, B, L};
	int adjacent_cube1[3] = {MIDDLE_RIGHT, UP, MIDDLE_LEFT};
	int adjacent_cube2[3] = {MIDDLE_RIGHT, DOWN, MIDDLE_LEFT};
	int movecounter;

	i = 0;
	while (i < 3)
	{
		if (rubik->cube[sides[i]][UP] == F)
		{
			movecounter = - get_turn_direction(U,
				rubik->cube[U][adjacent_cube1[i]], rubik->fb_order);
			add_move_by_side_number(rubik, F, movecounter);
			add_move_by_side_number(rubik, U, i + 1);
			add_move_by_side_number(rubik, F, -1 * movecounter);
		}
		if (rubik->cube[sides[i]][DOWN] == F)
		{
			movecounter = - get_turn_direction(D,
				rubik->cube[D][adjacent_cube2[i]], rubik->fb_order);
			add_move_by_side_number(rubik, F, movecounter);
			add_move_by_side_number(rubik, D, -(i + 1));
			add_move_by_side_number(rubik, F, -1 * movecounter);
		}
		i++;
	}
}

void			align_leftright(t_cube *rubik, int i)
{
	int sides[3] = {D, B, U};
	int adjacent_cube1[3] = {DOWN, MIDDLE_RIGHT, UP};
	int adjacent_cube2[3] = {DOWN, MIDDLE_LEFT, UP};
	int movecounter;

	i = 0;
	while (i < 3)
	{
		if ((rubik->cube[sides[i]][MIDDLE_RIGHT] == F && i != 1) ||
				(rubik->cube[sides[i]][MIDDLE_LEFT] == F && i == 1))
		{
			movecounter = - get_turn_direction(R,
				rubik->cube[R][adjacent_cube1[i]], rubik->fb_order);
			add_move_by_side_number(rubik, F, movecounter);
			add_move_by_side_number(rubik, R, i + 1);
			add_move_by_side_number(rubik, F, -1 * movecounter);
		}
		if ((rubik->cube[sides[i]][MIDDLE_LEFT] == F && i != 1) || 
				(rubik->cube[sides[i]][MIDDLE_RIGHT] == F && i == 1))
		{
			movecounter = - get_turn_direction(L,
				rubik->cube[L][adjacent_cube2[i]], rubik->fb_order);
			add_move_by_side_number(rubik, F, movecounter);
			add_move_by_side_number(rubik, L, -(i + 1));
			add_move_by_side_number(rubik, F, -1 * movecounter);
		}
		i++;
	}
}

void		    align_edge_cubie(t_cube *rubik)
{
	align_updown(rubik, 0);
	align_leftright(rubik, 0);
}

static void		move_unreachable_cubie(t_cube *rubik)
{
	int sides_to_move[4] = {U, L, D, R};
	int side_on_F[4] = {UP, MIDDLE_LEFT, DOWN, MIDDLE_RIGHT};
	int i;
	int j;

	i = 0;
	while (i < 4)
	{
		if ((i % 2 == 1 && (rubik->cube[sides_to_move[i]][3] == F ||
				rubik->cube[sides_to_move[i]][5] == F)) ||
				(i % 2 == 0 && (rubik->cube[sides_to_move[i]][1] == F ||
				rubik->cube[sides_to_move[i]][7] == F)))
		{
			j = 0;
			while (rubik->cube[F][side_on_F[i]] == F && ++j)
				add_move_by_side_number(rubik, F, 1);
			add_move_by_side_number(rubik, sides_to_move[i], 1);
			if (j > 0)
				add_move_by_side_number(rubik, F, -(j % 4));
			return ;
		}
		i++;
	}
}

static void		move_wrong_place_cubie(t_cube *rubik)
{
	int sides_to_move[4] = {U, L, D, R};
	int cubie[4] = {DOWN, MIDDLE_RIGHT, UP, MIDDLE_LEFT};
	int i;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[sides_to_move[i]][cubie[i]] != sides_to_move[i])
		{
			add_move_by_side_number(rubik, sides_to_move[i], 1);
		}
		i++;
	}
}

void			solve_phase_1(t_cube *rubik)
{
	int i = 0;

	print_cube(rubik->cube);
    while (!is_phase_1_done(rubik->cube) && i++ < 10)
    {
		align_edge_cubie(rubik);
		move_wrong_place_cubie(rubik);
		move_unreachable_cubie(rubik);
		print_cube(rubik->cube);
		print_moves(rubik);
    }
	if (is_phase_1_done(rubik->cube))
		ft_putstr("phase 1 done\n");
	else
	{
		ft_putstr("phase 1 not done lol\n");
		exit(EXIT_FAILURE);
	}
}