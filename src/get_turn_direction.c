/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_turn_direction.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/09 16:05:14 by sderet            #+#    #+#             */
/*   Updated: 2021/12/10 20:49:30 by sderet           ###   ########.fr       */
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

int				get_position_turned(int origin, int how_many, int order[4])
{
	int i;
	int tmppos;

	i = -1;
	tmppos = -1;
	while (++i < 4 && tmppos == -1)
		if (order[i] == origin)
			tmppos = i;
	tmppos = tmppos + how_many;
	ft_putnbr(how_many);
	ft_putstr("represente\n");
	if (tmppos < 0)
		tmppos += 4;
	if (tmppos > 3)
		tmppos -= 4;
	return (order[tmppos]);
}

void	check_broken_cube(t_cube *rubik)
{
	int sides1[3] = {F, U, R};
	int	group1[3] = {UP_RIGHT, DOWN_RIGHT, UP_LEFT};
	//int sides1[3] = {F, U, L};
	//int group1[3] = {UP_LEFT, DOWN_LEFT, UP_RIGHT};
	//int sides1[3] = {F, D, R};
	//int group1[3] = {DOWN_RIGHT, UP_RIGHT, DOWN_LEFT};
	//int sides1[3] = {F, D, L};
	//int group1[3] = {DOWN_LEFT, UP_LEFT, DOWN_RIGHT};
	//int sides1[3] = {B, U, L};
	//int	group1[3] = {UP_RIGHT, UP_LEFT, UP_LEFT};
	//int sides1[3] = {B, U, R};
	//int	group1[3] = {UP_LEFT, UP_RIGHT, UP_RIGHT};
	//int sides1[3] = {B, D, L};
	//int	group1[3] = {DOWN_RIGHT, DOWN_LEFT, DOWN_LEFT};
	//int sides1[3] = {B, D, R};
	//int	group1[3] = {DOWN_LEFT, DOWN_RIGHT, DOWN_RIGHT};

	int i;
	int j;
	i = 0;
	j = 0;
	int value = -1;
	value = rubik->cube[0][0];
	while (i < 3)
	{
		while (j < 3)
		{
			if (i != j && rubik->cube[sides1[i]][group1[i]] == rubik->cube[sides1[j]][group1[j]])
			{
				ft_putnbr(i);
				ft_putnbr(j);
				ft_putchar('\n');
				ft_putstr("bro I'm so fucking mad\n");
				
				print_cube(rubik->cube);
				exit(1);
			}
			j++;
		}
		i++;
	}
}