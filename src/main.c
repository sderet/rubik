/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/26 13:45:13 by sderet            #+#    #+#             */
/*   Updated: 2022/03/17 16:55:13 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"

void	init_cube(t_cube *cube)
{
	int i;
	int j;

	i = 0;
	while (i < 6)
	{
		j = 0;
		while (j < 9)
		{
			cube->cube[i][j] = i;
			j++;
		}
		i++;
	}
}

void	print_cube(char cube[6][9])
{
	int i;
	int j;
	char sides[6] = {'F', 'R', 'U', 'B', 'L', 'D'};

	i = 0;
	while (i < 6)
	{
		j = 0;
		while (j < 9)
		{
			ft_putchar(sides[(unsigned char)(cube[i][j])]);
			if ((j + 1) % 3 == 0)
				ft_putchar('\n');
			j++;
		}
		ft_putchar('\n');
		i++;
	}
	ft_putchar('\n');
}

void	print_moves(t_cube *rubik)
{
	int i;

	i = 0;
	while (i < rubik->move_list_size)
	{
		ft_putstr(rubik->move_list[i]);
		ft_putchar(' ');
		i++;
	}
	ft_putchar('\n');
}

void	print_concat_moves(t_cube *rubik)
{
	int i;
	char current_move;
	char amount_to_move;

	i = 0;
	while (i < rubik->move_list_size)
	{
		amount_to_move = 0;
		current_move = rubik->move_list[i][0];
		while (i < rubik->move_list_size && rubik->move_list[i][0] == current_move)
		{
			if (rubik->move_list[i][1] == '2')
				amount_to_move += 2;
			else if (rubik->move_list[i][1] == '\'')
				amount_to_move += -1;
			else
				amount_to_move += 1;
			i++;
		}
		if (amount_to_move != 0)
		{
			amount_to_move = amount_to_move % 4;
			ft_putchar(current_move);
			if (amount_to_move % 2 == 0)
				ft_putchar('2');
			if (amount_to_move == -1 || amount_to_move == 3)
				ft_putchar('\'');
			ft_putchar(' ');
		}
	}
	ft_putchar('\n');
}

int		is_solved(char cube[6][9])
{
	int 	i;
	int 	j;
	char	compare_to;

	i = 0;
	while (i < 6)
	{
		j = 0;
		compare_to = cube[i][0];
		while (j < 9)
		{
			if (compare_to != cube[i][j])
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int		face_contains_color(char cube[6][9], int face, int color)
{
	int i;

	i = 0;
	while (i < 9)
	{
		if (cube[face][i] == color)
		{
			return (i);
		}
		i++;
	}
	return (-1);
}

int put_error(char *str)
{
	ft_putstr(str);
	return (1);
}

void	init_misc(t_cube *rubik)
{
	int	tmplr[4] = {F, D, B, U};
	int tmpud[4] = {F, R, B, L};
	int tmpfb[4] = {U, R, D, L};

	rubik->turning_functions[F] = turn_f;
	rubik->turning_functions[R] = turn_r;
	rubik->turning_functions[U] = turn_u;
	rubik->turning_functions[B] = turn_b;
	rubik->turning_functions[L] = turn_l;
	rubik->turning_functions[D] = turn_d;
	rubik->moves[0] = 'F';
	rubik->moves[1] = 'R';
	rubik->moves[2] = 'U';
	rubik->moves[3] = 'B';
	rubik->moves[4] = 'L';
	rubik->moves[5] = 'D';
	rubik->move_list_size = 0;
	ft_memcpy(rubik->lr_order, tmplr, sizeof(tmplr));
	ft_memcpy(rubik->ud_order, tmpud, sizeof(tmpud));
	ft_memcpy(rubik->fb_order, tmpfb, sizeof(tmpfb));
}

void	add_move_by_side_number(t_cube *rubik, int move, int how_many)
{
	char *strmove;
	char *tmp;
	char move_final[3];

	ft_bzero(move_final, sizeof(char) * 3);
	if (how_many == 0 || how_many == 4 || how_many == -4)
		return ;
	tmp = ft_strsub(rubik->moves, move, 1);
	strmove = ft_strjoin(tmp, "");
	free(tmp);
	tmp = strmove;
	if (how_many == 2 || how_many == -2)
	{
		strmove = ft_strjoin(strmove, "2");
		free(tmp);
	}
	else if (how_many == 3 || how_many == -1)
	{
		strmove = ft_strjoin(strmove, "'");
		free(tmp);
	}
	ft_strcpy(move_final, strmove);
	add_move(rubik, move_final);
	free(strmove);
}

void	add_move(t_cube *rubik, char move[3])
{
	int		reverse;
	int		i;

	reverse = FALSE;
	if (ft_strstr(move, "\'"))
		reverse = TRUE;
	i = -1;
	while(++i < 6)
	{
			if (move[0] == rubik->moves[i])
			{
				if (ft_strstr(move, "2"))
					(rubik->turning_functions[i]) (rubik, reverse);
				(rubik->turning_functions[i]) (rubik, reverse);
			}
	}
	ft_memcpy(rubik->move_list[rubik->move_list_size], move, sizeof(char) * 3);
	rubik->move_list_size++;
}

int		verify_args(char **argv, t_cube *rubik)
{
	int i;
	int j;
	int is_valid;

	i = 0;
	while (argv[1][i])
	{
		is_valid = FALSE;
		if (argv[1][i] == '2' ||
			argv[1][i] == '\'' ||
			argv[1][i] == ' ')
			is_valid = TRUE;
		else
		{
			j = 0;
			while (j < 6)
			{
				if (argv[1][i] == rubik->moves[j])
						is_valid = TRUE;
				j++;
			}
		}
		if (is_valid == FALSE)
			return (FALSE);
		i++;
	}
	return (TRUE);
}

void	check_args(char **argv, t_cube *rubik)
{
	int			i;
	int			i2;
	char		**instructions;
	int			reverse;
	int			is_done;
	int			error;

	instructions = ft_strsplit(argv[1], ' ');
	i = -1;
	error = FALSE;
	while (++i < (int)ft_strlistlen(instructions))
	{
		i2 = -1;
		is_done = FALSE;
		if (ft_strlen(instructions[i]) > 2)
			error = TRUE;
		while(++i2 < 6 && error == FALSE)
		{
			if (is_done == FALSE && instructions[i][0] == rubik->moves[i2] && error == FALSE)
			{
				reverse = FALSE;
				if (ft_strstr(instructions[i], "\'"))
					reverse = TRUE;
				if (ft_strstr(instructions[i], "2"))
					(rubik->turning_functions[i2]) (rubik, reverse);
				(rubik->turning_functions[i2]) (rubik, reverse);
				free(instructions[i]);
				is_done = TRUE;
			}
		}
		if (is_done == FALSE)
			error = TRUE;
		if (error == TRUE)
			free(instructions[i]);
	}
	free(instructions);
	if (error == TRUE)
	{
		ft_putstr("Error: this move sequence is invalid.\n");
		exit(EXIT_FAILURE);
	}
}

//https://www.youtube.com/watch?v=EVxOn0QVVoE
//https://github.com/Wiston999/python-rubik/blob/master/rubik_solver/Solver/CFOP/F2LSolver.py
int main(int argc, char **argv)
{
	t_cube *rubik;
	t_cube *copy;

	if (argc < 2)
		return (put_error("Usage: ./rubik \"[valid move sequence]\"\n"));
	rubik = (t_cube*)malloc(sizeof(t_cube));
	copy = (t_cube*)malloc(sizeof(t_cube));

	if (!rubik || !copy)
	{
		ft_putstr("Error: not enough memory.\n");
		exit(EXIT_FAILURE);
	}
	init_cube(rubik);
	init_misc(rubik);
	if (!verify_args(argv, rubik))
		return (put_error("Error: this move sequence is invalid.\n"));
	check_args(argv, rubik);
	solve_phase_1(rubik);
	ft_putnbr(rubik->move_list_size);
	ft_putchar('\n');

	ft_memcpy(copy, rubik, sizeof(t_cube));
	solve_f2l(rubik);
	//if (is_f2l_done(rubik->cube) == FALSE)
	//{
	//	ft_putstr("couldnt f2l\n");
	//	print_concat_moves(copy);
	//	solve_phase_2(copy);
	//	ft_putnbr(copy->move_list_size);
	//	ft_putchar('\n');
	//	solve_phase_3(copy);
	//	ft_putnbr(copy->move_list_size);
	//	ft_putchar('\n');
	//	ft_memcpy(rubik, copy, sizeof(t_cube));
	//}
	solve_phase_2(copy);
	ft_putnbr(copy->move_list_size);
	ft_putchar('\n');
	solve_phase_3(copy);
	ft_putnbr(copy->move_list_size);
	ft_putchar('\n');
	if (is_f2l_done(rubik->cube) == FALSE || copy->move_list_size < rubik->move_list_size)
		ft_memcpy(rubik, copy, sizeof(t_cube));

	ft_putnbr(rubik->move_list_size);
	ft_putchar('\n');
	solve_phase_4(rubik);
	ft_putnbr(rubik->move_list_size);
	ft_putchar('\n');
	solve_phase_5(rubik);
	ft_putnbr(rubik->move_list_size);
	ft_putchar('\n');
	solve_phase_6(rubik);
	ft_putnbr(rubik->move_list_size);
	ft_putchar('\n');
	solve_phase_7(rubik);
	ft_putnbr(rubik->move_list_size);
	ft_putchar('\n');
	print_concat_moves(rubik);
	free(rubik);
	free(copy);
	return (0);
}