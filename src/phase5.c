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

int		is_phase_5_done(char cube[6][9])
{
	if (is_phase_4_done(cube) == TRUE &&
			cube[U][UP] == U && cube[L][MIDDLE_LEFT] == L &&
			cube[R][MIDDLE_RIGHT] == R && cube[D][DOWN] == D)
			return (TRUE);
	return (FALSE);
}

static void		back_edges(t_cube *rubik)
{
	int i;
	int origin[4] = {L, D, R, U};
	int exact_place[4] = {MIDDLE_LEFT, DOWN, MIDDLE_RIGHT, UP};
	int exact_place_turned[4] = {DOWN, MIDDLE_RIGHT, UP, MIDDLE_LEFT};
	int turned;
	
	i = -1;
	while (++i < 4)
	{
		turned = get_position_turned(origin[i], -1, rubik->fb_order);
		if (rubik->cube[origin[i]][exact_place[i]] == turned ||
			rubik->cube[turned][exact_place_turned[i]] == origin[i])
		{
			turned = get_position_turned(origin[i], 1, rubik->fb_order);
			add_move_by_side_number(rubik, turned, 1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, turned, -1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, turned, 1);
			add_move_by_side_number(rubik, B, 2);
			add_move_by_side_number(rubik, turned, -1);
			add_move_by_side_number(rubik, B, 1);
		}
	}
}

static void		back_edges_opposites(t_cube *rubik)
{
	int i;
	int origin[4] = {L, D, R, U};
	int exact_place[4] = {MIDDLE_LEFT, DOWN, MIDDLE_RIGHT, UP};
	int turned;

	i = -1;
	while (++i < 4)
	{
		turned = get_position_turned(origin[i], -2, rubik->fb_order);
		if (rubik->cube[origin[i]][exact_place[i]] == turned)
		{
			ft_putstr("deez");
			turned = get_position_turned(origin[i], 1, rubik->fb_order);
			add_move_by_side_number(rubik, turned, 1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, turned, -1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, turned, 1);
			add_move_by_side_number(rubik, B, 2);
			add_move_by_side_number(rubik, turned, -1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, origin[i], 1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, origin[i], -1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, origin[i], 1);
			add_move_by_side_number(rubik, B, 2);
			add_move_by_side_number(rubik, origin[i], -1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, turned, 1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, turned, -1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, turned, 1);
			add_move_by_side_number(rubik, B, 2);
			add_move_by_side_number(rubik, turned, -1);
			add_move_by_side_number(rubik, B, 1);
			return ;
		}
	}
}

void			solve_phase_5(t_cube *rubik)
{
	int i = 0;

	while (!is_phase_5_done(rubik->cube) && i++ < 10)
	{
		back_edges(rubik);
		back_edges_opposites(rubik);
		print_cube(rubik->cube);
		print_moves(rubik);
	}
	if (is_phase_5_done(rubik->cube))
		ft_putstr("phase 5 done\n");
	else
	{
		ft_putstr("phase 5 not done lol\n");
		exit(EXIT_FAILURE);
	}
}
