/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/16 19:16:32 by sderet            #+#    #+#             */
/*   Updated: 2022/01/14 20:08:33 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

int		is_phase_3_done(char cube[6][9])
{
	int i;

	i = -1;
	while (++i < 9)
		if (cube[F][i] != F || (i < 6 && cube[D][i] != D) ||
			(i > 2 && cube[U][i] != U) ||
			(cube[L][i] != L && i != 0 && i != 3 && i != 6) ||
			(cube[R][i] != R && i != 2 && i != 5 && i != 8))
			return (FALSE);
	return (TRUE);
}

void			turn_back(t_cube *rubik)
{
	add_move_by_side_number(rubik, B, -1);
}

static void		move_wrong_cubie(t_cube *rubik)
{
	int sides[8] = {U, MIDDLE_RIGHT, R, DOWN, D, MIDDLE_LEFT, L, UP};
	int adj[8] = {R, UP, D, MIDDLE_RIGHT, L, DOWN, U, MIDDLE_LEFT};
	int down_cubies[4] = {UP, MIDDLE_LEFT, DOWN, MIDDLE_RIGHT};
	int i;

	i = 0;
	while (i < 4)
	{
		if ((rubik->cube[sides[i * 2]][sides[(i * 2) + 1]] != sides[i * 2] ||
			rubik->cube[adj[i * 2]][adj[(i * 2) + 1]] != adj[i * 2]) &&
			rubik->cube[sides[i * 2]][sides[(i * 2) + 1]] != B &&
			rubik->cube[adj[i * 2]][adj[(i * 2) + 1]] != B &&
			rubik->cube[B][down_cubies[i]] == B)
		{
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, adj[i * 2], 1);
			add_move_by_side_number(rubik, B, -1);
			add_move_by_side_number(rubik, adj[i * 2], -1);
			add_move_by_side_number(rubik, B, -1);
			add_move_by_side_number(rubik, sides[i * 2], -1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, sides[i * 2], 1);
		}
		i++;
	}
}

static void		move_unsolvable_cubie(t_cube *rubik)
{
	int sides[8] = {U, MIDDLE_RIGHT, R, DOWN, D, MIDDLE_LEFT, L, UP};
	int adj[8] = {R, UP, D, MIDDLE_RIGHT, L, DOWN, U, MIDDLE_LEFT};
	int i;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[sides[i * 2]][sides[(i * 2) + 1]] != sides[i * 2] ||
			rubik->cube[adj[i * 2]][adj[(i * 2) + 1]] != adj[i * 2])
		{
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, adj[i * 2], 1);
			add_move_by_side_number(rubik, B, -1);
			add_move_by_side_number(rubik, adj[i * 2], -1);
			add_move_by_side_number(rubik, B, -1);
			add_move_by_side_number(rubik, sides[i * 2], -1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, sides[i * 2], 1);
			return;
		}
		i++;
	}
}

static void		move_unreachable_cubie(t_cube *rubik)
{
	int sides[8] = {U, MIDDLE_RIGHT, R, DOWN, D, MIDDLE_LEFT, L, UP};
	int adj[8] = {R, UP, D, MIDDLE_RIGHT, L, DOWN, U, MIDDLE_LEFT};
	int i;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[sides[i * 2]][sides[(i * 2) + 1]] == adj[i * 2] &&
			rubik->cube[adj[i * 2]][adj[(i * 2) + 1]] == sides[i * 2])
		{
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, adj[i * 2], 1);
			add_move_by_side_number(rubik, B, -1);
			add_move_by_side_number(rubik, adj[i * 2], -1);
			add_move_by_side_number(rubik, B, -1);
			add_move_by_side_number(rubik, sides[i * 2], -1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, sides[i * 2], 1);
		}
		i++;
	}
}

void			bottom_row_to_correct_cubie(t_cube *rubik, int dest)
{
	int sides[8] = {U, UP, R, MIDDLE_RIGHT, D, DOWN, L, MIDDLE_LEFT};
	int down_cubies[4] = {UP, MIDDLE_LEFT, DOWN, MIDDLE_RIGHT};
	int i;
	int direction;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[sides[i * 2]][sides[(i * 2) + 1]] == sides[i * 2] &&
			rubik->cube[B][down_cubies[i]] != B)
		{
			direction = get_turn_direction(sides[i * 2],
				rubik->cube[B][down_cubies[i]], rubik->fb_order);
			dest = get_position_turned(sides[i * 2], direction, rubik->fb_order);
			add_move_by_side_number(rubik, B, direction * 1);
			add_move_by_side_number(rubik, dest, direction * 1);
			add_move_by_side_number(rubik, B, direction * -1);
			add_move_by_side_number(rubik, dest, direction * -1);
			add_move_by_side_number(rubik, B, direction * -1);
			add_move_by_side_number(rubik, sides[i * 2], direction * -1);
			add_move_by_side_number(rubik, B, direction * 1);
			add_move_by_side_number(rubik, sides[i * 2], direction * 1);
		}
		i++;
	}
}

void			solve_phase_3(t_cube *rubik)
{
	int no_change_counter;
	int previous_total_moves;

	no_change_counter = 0;
	while (!is_phase_3_done(rubik->cube))
	{
		previous_total_moves = rubik->move_list_size;
		bottom_row_to_correct_cubie(rubik, 0);
		turn_back(rubik);
		move_wrong_cubie(rubik);
		move_unreachable_cubie(rubik);
		if (previous_total_moves + 1 == rubik->move_list_size)
			no_change_counter += 1;
		else
			no_change_counter = 0;
		if (no_change_counter >= 4)
			move_unsolvable_cubie(rubik);
	}
	if (!is_phase_3_done(rubik->cube))
	{
		ft_putstr("phase 3 not done\n");
		exit(EXIT_FAILURE);
	}
}
