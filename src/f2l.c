/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   f2l.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/16 19:16:32 by sderet            #+#    #+#             */
/*   Updated: 2022/03/17 17:57:42 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

int		is_f2l_done(char cube[6][9])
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

int				find_back_corner(t_cube *rubik)
{
	int	sides[4] = {U, R, D, L};
	int cubies[8] = {UP_LEFT, UP_RIGHT,
					DOWN_LEFT, DOWN_RIGHT,
					DOWN_RIGHT, DOWN_LEFT,
					UP_RIGHT, UP_LEFT};
	int i;
	int after_rotation;

	i = 0;
	while (i < 4)
	{
		after_rotation = get_position_turned(sides[i], 1, rubik->fb_order);
		if (1 > (rubik->cube[B][cubies[i * 2]] == F)
			+ (rubik->cube[sides[i]][cubies[(i * 2) + 1]] == F)
			+ (rubik->cube[after_rotation][cubies[(i * 2) + 1]] == F))
			return (i);
		i++;
	}
	return (-1);
}

void			get_corner(t_cube *rubik, int i)
{
	int	sides[4] = {U, R, D, L};
	int cubies[8] = {UP_LEFT, UP_RIGHT,
					DOWN_LEFT, DOWN_RIGHT,
					DOWN_RIGHT, DOWN_LEFT,
					UP_RIGHT, UP_LEFT};
	int after_rotation;

	after_rotation = get_position_turned(sides[i], 1, rubik->fb_order);
	rubik->stored_corner[0] = rubik->cube[sides[i]][cubies[(i * 2) + 1]];
	rubik->stored_corner[1] = rubik->cube[after_rotation][cubies[(i * 2) + 1]];
	rubik->stored_corner[2] = rubik->cube[B][cubies[i * 2]];
}

int				find_corresponding_side(t_cube *rubik, int i)
{
	int	sides[4] = {U, R, D, L};
	int cubies[8] = {UP, UP,
					MIDDLE_LEFT, MIDDLE_RIGHT,
					DOWN, DOWN,
					MIDDLE_RIGHT, MIDDLE_LEFT};
	int i;

	i = 0;
	while (i < 4)
	{
		if (rubik->cube[sides[i]][cubies[i * 2]] == rubik->stored_corner[0])
		i++;
	}
}

void			solve_f2l(t_cube *rubik)
{
	int	back_corner;
	while (!is_f2l_done(rubik->cube))
	{
		back_corner = find_back_corner(rubik);
	}
	if (!is_f2l_done(rubik->cube))
	{
		ft_putstr("f2l not done\n");
		exit(EXIT_FAILURE);
	}
}
