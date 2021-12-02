/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/26 13:45:22 by sderet            #+#    #+#             */
/*   Updated: 2021/12/02 19:36:59 by sderet           ###   ########.fr       */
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

static int		is_first_cube_set(char cube[6][9])
{
    return ((cube[F][MIDDLE] == cube[F][MIDDLE_LEFT] &&
            cube[L][MIDDLE_RIGHT] == cube[L][MIDDLE]) ||
            (cube[F][MIDDLE] == cube[F][MIDDLE_RIGHT] &&
            cube[R][MIDDLE_LEFT] == cube[R][MIDDLE]) ||
            (cube[F][MIDDLE] == cube[F][UP] &&
            cube[D][UP] == cube[D][MIDDLE]) ||
            (cube[U][DOWN] == cube[U][MIDDLE] &&
            cube[F][MIDDLE] == cube[F][DOWN]));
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

void		    align_subsequent_cubes(t_cube *rubik)
{
	int sides[3] = {R, B, L};
	int rl[3] = {D, B, U};
	int i;

	i = 0;
	while (i < 3)
	{
		// faire en sorte de les mettre avec les bons cotés et pas seulement
		// sur la croix.
		// ajouter une fonction qui donne l'autre couleur d'un coté?
		if (rubik->cube[sides[i]][UP] == F)
			add_move_by_side_number(rubik, sides[i], i);
		if (rubik->cube[sides[i]][DOWN] == F)
			add_move_by_side_number(rubik, sides[i], -i);
		i++;
	}
	return ;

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

void		    align_first_cube(t_cube *rubik)
{
	if (rubik->cube[R][UP] == F)
		return (add_move(rubik, "U"));
	if (rubik->cube[L][UP] == F)
		return (add_move(rubik, "U'"));
	if (rubik->cube[B][UP] == F)
		return (add_move(rubik, "U2"));
	if (rubik->cube[D][MIDDLE_RIGHT] == F)
		return (add_move(rubik, "R"));
	if (rubik->cube[U][MIDDLE_RIGHT] == F)
		return (add_move(rubik, "R'"));
	if (rubik->cube[B][MIDDLE_LEFT] == F)
		return (add_move(rubik, "R2"));
	if (rubik->cube[U][MIDDLE_LEFT] == F)
		return (add_move(rubik, "L"));
	if (rubik->cube[D][MIDDLE_LEFT] == F)
		return (add_move(rubik, "L'"));
	if (rubik->cube[B][MIDDLE_RIGHT] == F)
		return (add_move(rubik, "L2"));
	if (rubik->cube[L][DOWN] == F)
		return (add_move(rubik, "D"));
	if (rubik->cube[R][DOWN] == F)
		return (add_move(rubik, "D'"));
	if (rubik->cube[B][DOWN] == F)
		return (add_move(rubik, "D2"));
}

void			rotate_first_cube(t_cube *rubik)
{
	int i;

	if (rubik->cube[F][MIDDLE_LEFT] == F &&
			(i = get_turn_direction(L, rubik->cube[L][5], rubik->fb_order)))
		return (add_move_by_side_number(rubik, F, i));
	if (rubik->cube[F][MIDDLE_RIGHT] == F &&
			(i = get_turn_direction(R, rubik->cube[R][3], rubik->fb_order)))
		return (add_move_by_side_number(rubik, F, i));
	if (rubik->cube[F][UP] == F &&
			(i = get_turn_direction(U, rubik->cube[U][7], rubik->fb_order)))
		return (add_move_by_side_number(rubik, F, i));
	if (rubik->cube[F][DOWN] == F &&
			(i = get_turn_direction(D, rubik->cube[D][1], rubik->fb_order)))
		return (add_move_by_side_number(rubik, F, i));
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
		if ((i % 2 == 0 && (rubik->cube[sides_to_move[i]][3] == F ||
				rubik->cube[sides_to_move[i]][5] == F)) ||
				(i % 2 == 1 && (rubik->cube[sides_to_move[i]][1] == F ||
				rubik->cube[sides_to_move[i]][7] == F)))
		{
			j = 0;
			while (rubik->cube[F][side_on_F[i]] == F && ++j)
				add_move_by_side_number(rubik, F, 1);
			add_move_by_side_number(rubik, i, 1);
			if (j > 0)
				add_move_by_side_number(rubik, F, -(j % 4));
		}
		i++;
	}
}

void			solve_phase_1(t_cube *rubik)
{
	int i = 0;


	print_cube(rubik->cube);
	while (!is_first_cube_set(rubik->cube))
	{
		align_first_cube(rubik);
		rotate_first_cube(rubik);
		move_unreachable_cube(rubik);
		print_cube(rubik->cube);
	}
	ft_putstr("first cube aligned\n");
    while (!is_phase_1_done(rubik->cube) && i++ < 10)
    {
        align_in_one_rotation(rubik);
		
		print_cube(rubik->cube);
		move_unreachable_cube(rubik);
    }
	ft_putstr("phase 1 done\n");
}