/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phase3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/16 19:16:32 by sderet            #+#    #+#             */
/*   Updated: 2021/12/16 20:59:44 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

static int		is_phase_3_done(char cube[6][9])
{
	int i;

	i = -1;
	while (++i < 9)
		if (cube[F][i] != F || (i < 6 && cube[D][i] != D) ||
			(i > 2 && cube[U][i] != U) ||
			(cube[L][i] != L && i != 0 && i != 3 && i != 6) ||
			(cube[R][i] != R && i != 2 && i != 5 && i != 8))
			return(FALSE);
}

void			face_good_side(t_cube *rubik)
{
	int sides[4] = {U, R, D, L};
	int down_cubies[4] = {UP, MIDDLE_LEFT, DOWN, MIDDLE_RIGHT};
	int i;

	i = 0;
}

void			solve_phase_3(t_cube *rubik)
{
	int i = 0;
	
	while (!is_phase_3_done(rubik->cube) && i++ < 10)
	{
		print_cube(rubik->cube);
		print_moves(rubik);
	}
	if (is_phase_3_done(rubik->cube))
		ft_putstr("phase 3 done\n");
	else
		ft_putstr("phase 3 not done lol\n");
}
