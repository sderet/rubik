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

int		is_phase_6_done(t_cube *rubik)
{
	int	sides[4] = {U, R, D, L};
	int cubies[8] = {UP_LEFT, UP_RIGHT,
					DOWN_LEFT, DOWN_RIGHT,
					DOWN_RIGHT, DOWN_LEFT,
					UP_RIGHT, UP_LEFT};
	int after_rotation;
	int i;

	if (is_phase_5_done(rubik->cube) == TRUE)
	{
		i = 0;
		while (i < 4)
		{
			after_rotation = get_position_turned(sides[i], 1, rubik->fb_order);
			if (2 > (rubik->cube[B][cubies[i * 2]] == sides[i] ||
						rubik->cube[B][cubies[i * 2]] == after_rotation)
					+ (rubik->cube[sides[i]][cubies[(i * 2) + 1]] == sides[i] ||
						rubik->cube[sides[i]][cubies[(i * 2) + 1]] == after_rotation)
					+ (rubik->cube[after_rotation][cubies[(i * 2) + 1]] == sides[i] ||
						rubik->cube[after_rotation][cubies[(i * 2) + 1]] == after_rotation))
				return FALSE;
			i++;
		}
		return (TRUE);
	}
	return (FALSE);
}

void			phase6_turns(t_cube *rubik, int i)
{
	int	sides[4] = {U, R, D, L};
	int after_rotation;

	after_rotation = get_position_turned(sides[i], 2, rubik->fb_order);
	add_move_by_side_number(rubik, B, 1);
	add_move_by_side_number(rubik, sides[i], 1);
	add_move_by_side_number(rubik, B, -1);
	add_move_by_side_number(rubik, after_rotation, -1);
	add_move_by_side_number(rubik, B, 1);
	add_move_by_side_number(rubik, sides[i], -1);
	add_move_by_side_number(rubik, B, -1);
	add_move_by_side_number(rubik, after_rotation, 1);
}

void			position_back_corners(t_cube *rubik)
{
	int	sides[4] = {U, R, D, L};
	int cubies[8] = {UP_LEFT, UP_RIGHT,
					DOWN_LEFT, DOWN_RIGHT,
					DOWN_RIGHT, DOWN_LEFT,
					UP_RIGHT, UP_LEFT};
	int after_rotation;
	int i;

	i = 0;
	while (i < 4)
	{
		after_rotation = get_position_turned(sides[i], 1, rubik->fb_order);
		if (2 <= (rubik->cube[B][cubies[i * 2]] == sides[i] ||
					rubik->cube[B][cubies[i * 2]] == after_rotation)
				+ (rubik->cube[sides[i]][cubies[(i * 2) + 1]] == sides[i] ||
					rubik->cube[sides[i]][cubies[(i * 2) + 1]] == after_rotation)
				+ (rubik->cube[after_rotation][cubies[(i * 2) + 1]] == sides[i] ||
					rubik->cube[after_rotation][cubies[(i * 2) + 1]] == after_rotation))
		{
			ft_putnbr((rubik->cube[B][cubies[i * 2]] == sides[i] ||
					rubik->cube[B][cubies[i * 2]] == after_rotation)
				+ (rubik->cube[sides[i]][cubies[(i * 2) + 1]] == sides[i] ||
					rubik->cube[sides[i]][cubies[(i * 2) + 1]] == after_rotation)
				+ (rubik->cube[after_rotation][cubies[(i * 2) + 1]] == sides[i] ||
					rubik->cube[after_rotation][cubies[(i * 2) + 1]] == after_rotation));
			ft_putchar('\n');
			phase6_turns(rubik, i);
			return ;
		}
		i++;
	}
	phase6_turns(rubik, 0);
}

void			solve_phase_6(t_cube *rubik)
{
	int i = 0;

	while (!is_phase_6_done(rubik) && i++ < 5)
	{
		position_back_corners(rubik);
		print_cube(rubik->cube);
		print_moves(rubik);
	}
	if (is_phase_6_done(rubik))
		ft_putstr("phase 6 done\n");
	else
	{
		ft_putstr("phase 6 not done lol\n");
		exit(EXIT_FAILURE);
	}
}
