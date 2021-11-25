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
			//cube->cube[i][j] = j;
			j++;
		}
		i++;
	}
}

void	print_cube(char cube[6][9])
{
	int i;
	int j;

	i = 0;
	while (i < 6)
	{
		j = 0;
		while (j < 9)
		{
			ft_putnbr(cube[i][j]);
			if ((j + 1) % 3 == 0)
				ft_putchar('\n');
			j++;
		}
		ft_putchar('\n');
		i++;
	}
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

int put_error(char *str)
{
	ft_putstr(str);
	return (1);
}

void	init_misc(t_cube *rubik)
{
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
	ft_bzero(&rubik->move_list, sizeof(rubik->move_list));
}

void	add_move(t_cube *rubik, char *move)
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
	ft_strncpy(rubik->move_list[rubik->move_list_size], move, 3);
}

void	check_args(char **argv, t_cube *rubik)
{
	int			i;
	int			i2;
	char		**instructions;
	int			reverse;

	instructions = ft_strsplit(argv[1], ' ');
	i = -1;
	while (++i < (int)ft_strlistlen(instructions))
	{
		i2 = -1;
		while(++i2 < 6)
			if (instructions[i][0] == rubik->moves[i2])
			{
				reverse = FALSE;
				if (ft_strstr(instructions[i], "\'"))
					reverse = TRUE;
				if (ft_strstr(instructions[i], "2"))
					(rubik->turning_functions[i2]) (rubik, reverse);
				(rubik->turning_functions[i2]) (rubik, reverse);
				free(instructions[i]);
			}
	}
	free(instructions);
}

/*void	phase_1(t_cube *rubik)
{
	while (!is_phase1_solved(rubik->cube))
	{

	}
}*/

//https://github.com/sb-fox/42_rubik
//http://ozcubegirl.com/rubikscubesolution.html
int main(int argc, char **argv)
{
	t_cube *rubik;

	if (argc < 2)
		return (put_error("Usage: ./rubik \"[valid move sequence]\"\n"));
	rubik = (t_cube*)malloc(sizeof(t_cube));
	init_cube(rubik);
	init_misc(rubik);
	check_args(argv, rubik);
	print_cube(rubik->cube);
	solve_phase_1(rubik);
	print_cube(rubik->cube);
	ft_putnbr(is_solved(rubik->cube));
}