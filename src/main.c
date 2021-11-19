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

void	init_misc(t_cube *cubik)
{
	cubik->turning_functions[0] = turn_f;
	cubik->turning_functions[1] = turn_r;
	cubik->turning_functions[2] = turn_u;
	cubik->turning_functions[3] = turn_b;
	cubik->turning_functions[4] = turn_l;
	cubik->turning_functions[5] = turn_d;
	cubik->moves[0] = 'F';
	cubik->moves[1] = 'R';
	cubik->moves[2] = 'U';
	cubik->moves[3] = 'B';
	cubik->moves[4] = 'L';
	cubik->moves[5] = 'D';
}

void	check_args(char **argv, t_cube *cubik)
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
			if (instructions[i][0] == cubik->moves[i2])
			{
				reverse = FALSE;
				if (ft_strstr(instructions[i], "\'"))
					reverse = TRUE;
				if (ft_strstr(instructions[i], "2"))
					(cubik->turning_functions[i2]) (cubik, reverse);
				(cubik->turning_functions[i2]) (cubik, reverse);
			}
	}
	free(instructions);
}

void	phase_1(t_cube *cubik)
{
	while (!is_phase1_solved(cubik->cube))
	{

	}
}

//https://github.com/sb-fox/42_rubik
//http://ozcubegirl.com/rubikscubesolution.html
int main(int argc, char **argv)
{
	t_cube *cubik;

	if (argc < 2)
		return (put_error("Usage: ./rubik \"[valid move sequence]\"\n"));
	cubik = (t_cube*)malloc(sizeof(t_cube));
	init_cube(cubik);
	init_misc(cubik);
	check_args(argv, cubik);
	print_cube(cubik->cube);
	ft_putnbr(is_solved(cubik->cube));
}