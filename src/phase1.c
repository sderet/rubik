/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/26 13:45:22 by sderet            #+#    #+#             */
/*   Updated: 2021/12/03 19:14:04 by sderet           ###   ########.fr       */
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

/*
 *	Gets the right cube in place if it's only 1 rotation away from being there
*/
void		    align_in_one_rotation(t_cube *rubik)
{
	if (rubik->cube[R][UP] == F && rubik->cube[U][MIDDLE_RIGHT] == U)
		return (add_move(rubik, "U"));
	if (rubik->cube[L][UP] == F && rubik->cube[U][MIDDLE_LEFT] == U)
		return (add_move(rubik, "U'"));
	if (rubik->cube[B][UP] == F && rubik->cube[U][UP] == U)
		return (add_move(rubik, "U2"));
	if (rubik->cube[D][MIDDLE_RIGHT] == F && rubik->cube[R][DOWN] == R)
		return (add_move(rubik, "R"));
	if (rubik->cube[U][MIDDLE_RIGHT] == F && rubik->cube[R][UP] == R)
		return (add_move(rubik, "R'"));
	if (rubik->cube[B][MIDDLE_LEFT] == F && rubik->cube[R][MIDDLE_RIGHT] == R)
		return (add_move(rubik, "R2"));
	if (rubik->cube[U][MIDDLE_LEFT] == F && rubik->cube[L][UP] == L)
		return (add_move(rubik, "L"));
	if (rubik->cube[D][MIDDLE_LEFT] == F && rubik->cube[L][DOWN] == L)
		return (add_move(rubik, "L'"));
	if (rubik->cube[B][MIDDLE_RIGHT] == F && rubik->cube[L][MIDDLE_LEFT] == L)
		return (add_move(rubik, "L2"));
	if (rubik->cube[L][DOWN] == F && rubik->cube[D][MIDDLE_LEFT] == D)
		return (add_move(rubik, "D"));
	if (rubik->cube[R][DOWN] == F && rubik->cube[D][MIDDLE_RIGHT] == D)
		return (add_move(rubik, "D'"));
	if (rubik->cube[B][DOWN] == F && rubik->cube[D][DOWN] == D)
		return (add_move(rubik, "D2"));
}

void			align_updown(t_cube *rubik, int i)
{
	int sides[3] = {R, B, L};
	int adjacent_cube1[3] = {MIDDLE_RIGHT, UP, MIDDLE_LEFT};
	int adjacent_cube2[3] = {MIDDLE_LEFT, DOWN, MIDDLE_RIGHT};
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
	int adjacent_cube2[3] = {UP, MIDDLE_LEFT, DOWN};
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

void		    align_subsequent_cubes(t_cube *rubik)
{
	align_updown(rubik, 0);
	align_leftright(rubik, 0);
}

void			move_unreachable_cube(t_cube *rubik)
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

void			solve_phase_1(t_cube *rubik)
{
	int i = 0;


	print_cube(rubik->cube);
    align_in_one_rotation(rubik);
    while (!is_phase_1_done(rubik->cube) && i++ < 10)
    {
		align_subsequent_cubes(rubik);
		move_unreachable_cube(rubik);
		print_cube(rubik->cube);
		print_moves(rubik);
    }
	if (is_phase_1_done(rubik->cube))
		ft_putstr("phase 1 done\n");
}