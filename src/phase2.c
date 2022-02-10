/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/03 20:21:47 by sderet            #+#    #+#             */
/*   Updated: 2021/12/16 16:40:47 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

static int		is_phase_2_done(char cube[6][9])
{
	int i;

	i = -1;
	while (++i < 9)
		if (cube[F][i] != F)
			return(FALSE);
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

void			move_unreachable_cubies(t_cube *rubik)
{
	int faces[4] = {U, R, D, L};
	int cubies[8] = {DOWN_LEFT, DOWN_RIGHT, UP_LEFT, DOWN_LEFT,
					UP_RIGHT, UP_LEFT, DOWN_RIGHT, UP_RIGHT};
	int i;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[faces[i]][cubies[i * 2]] == F)
		{
			add_move_by_side_number(rubik, faces[i], 1);
			add_move_by_side_number(rubik, B, 2);
			add_move_by_side_number(rubik, faces[i], -1);
		}
		else if (rubik->cube[faces[i]][cubies[(i * 2) + 1]] == F)
		{
			add_move_by_side_number(rubik, faces[i], -1);
			add_move_by_side_number(rubik, B, 2);
			add_move_by_side_number(rubik, faces[i], 1);
		}
		i++;
	}
}

void			move_wrong_place_cubie(t_cube *rubik)
{
	int front_cubie[4] = {UP_LEFT, UP_RIGHT, DOWN_RIGHT, DOWN_LEFT};
	int sides[8] = {L, U, U, R, R, D, D, U};
	int side_cubies[8] = {UP_RIGHT, DOWN_LEFT, DOWN_RIGHT, UP_LEFT, DOWN_LEFT, UP_RIGHT, UP_LEFT, DOWN_RIGHT};
	int i;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[F][front_cubie[i]] == F &&
			(rubik->cube[sides[i * 2]][side_cubies[i * 2]] != sides[i * 2] ||
			rubik->cube[sides[(i * 2) + 1]][side_cubies[(i * 2) + 1]] != sides[(i * 2) + 1]))
		{
			add_move_by_side_number(rubik, sides[i * 2], -1);
			add_move_by_side_number(rubik, B, -1);
			add_move_by_side_number(rubik, sides[i * 2], 1);
		}
		i++;
	}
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

void			align_bottom_row_front_cubie(t_cube *rubik, int j)
{
	int i;
	int	back_cubies[4] = {UP_LEFT, UP_RIGHT, DOWN_RIGHT, DOWN_LEFT};
	int	bottom_row[8] = {R, UP_RIGHT, U, UP_LEFT, L, DOWN_LEFT, D, DOWN_RIGHT};
	int movement;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[bottom_row[i * 2]][bottom_row[(i * 2) + 1]] == F)
		{
			movement = - get_turn_direction(bottom_row[i * 2],
				rubik->cube[B][back_cubies[i]],
				rubik->fb_order);
			j = get_position_turned(bottom_row[i * 2], - movement, rubik->fb_order);
			add_move_by_side_number(rubik, B, movement);
			add_move_by_side_number(rubik, j, 1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, j, -1);
			return ;
		}
		i++;
	}
}

void			align_bottom_row_right_cubie(t_cube *rubik, int j)
{
	int i;
	int	back_cubies[4] = {UP_LEFT, UP_RIGHT, DOWN_RIGHT, DOWN_LEFT};
	int	bottom_row[8] = {U, UP_RIGHT, L, UP_LEFT, D, DOWN_LEFT, R, DOWN_RIGHT};
	int movement;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[bottom_row[i * 2]][bottom_row[(i * 2) + 1]] == F)
		{
			movement = - get_turn_direction(bottom_row[i * 2],
				rubik->cube[B][back_cubies[i]],
				rubik->fb_order);
			j = get_position_turned(bottom_row[i * 2], - movement, rubik->fb_order);
			add_move_by_side_number(rubik, B, movement);
			add_move_by_side_number(rubik, j, -1);
			add_move_by_side_number(rubik, B, -1);
			add_move_by_side_number(rubik, j, 1);
			return ;
		}
		i++;
	}
}

void			solve_phase_2(t_cube *rubik)
{
	int i = 0;
	
	while (!is_phase_2_done(rubik->cube) && i++ < 10)
	{
		align_back_cubie(rubik, 0);
		align_bottom_row_front_cubie(rubik, 0);
		align_bottom_row_right_cubie(rubik, 0);
		move_unreachable_cubies(rubik);
		move_wrong_place_cubie(rubik);
		print_cube(rubik->cube);
		print_moves(rubik);
	}
	if (is_phase_2_done(rubik->cube))
		ft_putstr("phase 2 done\n");
	else
	{
		ft_putstr("phase 2 not done lol\n");
		exit(EXIT_FAILURE);
	}
}