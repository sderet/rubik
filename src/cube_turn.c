#include "../head/rubik.h"

void	rotate_face(t_cube *cube, int face, int reverse, char tmpcube[6][9])
{
	char *tmp;

	tmp = (char*)malloc(sizeof(char) * 3);
	if (!tmp)
	{
		ft_putstr("Error: not enough memory.\n");
		exit(EXIT_FAILURE);
	}
	if (reverse == FALSE)
	{
		get_row(tmpcube[face], 0, tmp);
		set_col(cube->cube[face], 2, tmp, FALSE);
		get_col(tmpcube[face], 2, tmp);
		set_row(cube->cube[face], 2, tmp, TRUE);
		get_row(tmpcube[face], 2, tmp);
		set_col(cube->cube[face], 0, tmp, FALSE);
		get_col(tmpcube[face], 0, tmp);
		set_row(cube->cube[face], 0, tmp, TRUE);
		free(tmp);
		return ;
	}
	get_col(tmpcube[face], 2, tmp);
	set_row(cube->cube[face], 0, tmp, FALSE);
	get_row(tmpcube[face], 2, tmp);
	set_col(cube->cube[face], 2, tmp, TRUE);
	get_col(tmpcube[face], 0, tmp);
	set_row(cube->cube[face], 2, tmp, FALSE);
	get_row(tmpcube[face], 0, tmp);
	set_col(cube->cube[face], 0, tmp, TRUE);
	free(tmp);
}

void	turn_f(t_cube *cube, int reverse)
{
	char tmpcube[6][9];
	char *tmp;

	ft_memcpy(&tmpcube, &cube->cube, sizeof(cube->cube));
	rotate_face(cube, F, reverse, tmpcube);
	tmp = (char*)malloc(sizeof(char) * 3);
	if (!tmp)
	{
		ft_putstr("Error: not enough memory.\n");
		exit(EXIT_FAILURE);
	}
	if (reverse == FALSE)
	{
		get_row(tmpcube[U], 2, tmp);
		set_col(cube->cube[R], 0, tmp, FALSE);
		get_col(tmpcube[R], 0, tmp);
		set_row(cube->cube[D], 0, tmp, TRUE);
		get_row(tmpcube[D], 0, tmp);
		set_col(cube->cube[L], 2, tmp, FALSE);
		get_col(tmpcube[L], 2, tmp);
		set_row(cube->cube[U], 2, tmp, TRUE);
		free(tmp);
		return ;
	}
	get_col(tmpcube[R], 0, tmp);
	set_row(cube->cube[U], 2, tmp, FALSE);
	get_row(tmpcube[D], 0, tmp);
	set_col(cube->cube[R], 0, tmp, TRUE);
	get_col(tmpcube[L], 2, tmp);
	set_row(cube->cube[D], 0, tmp, FALSE);
	get_row(tmpcube[U], 2, tmp);
	set_col(cube->cube[L], 2, tmp, TRUE);
	free(tmp);
}

void	turn_b(t_cube *cube, int reverse)
{
	char tmpcube[6][9];
	char *tmp;

	ft_memcpy(&tmpcube, &cube->cube, sizeof(cube->cube));
	rotate_face(cube, B, reverse, tmpcube);
	tmp = (char*)malloc(sizeof(char) * 3);
	if (!tmp)
	{
		ft_putstr("Error: not enough memory.\n");
		exit(EXIT_FAILURE);
	}
	if (reverse == FALSE)
	{
		get_col(tmpcube[R], 2, tmp);
		set_row(cube->cube[U], 0, tmp, FALSE);
		get_row(tmpcube[D], 2, tmp);
		set_col(cube->cube[R], 2, tmp, TRUE);
		get_col(tmpcube[L], 0, tmp);
		set_row(cube->cube[D], 2, tmp, FALSE);
		get_row(tmpcube[U], 0, tmp);
		set_col(cube->cube[L], 0, tmp, TRUE);
		free(tmp);
		return ;
	}
	get_row(tmpcube[U], 0, tmp);
	set_col(cube->cube[R], 2, tmp, FALSE);
	get_col(tmpcube[R], 2, tmp);
	set_row(cube->cube[D], 2, tmp, TRUE);
	get_row(tmpcube[D], 2, tmp);
	set_col(cube->cube[L], 0, tmp, FALSE);
	get_col(tmpcube[L], 0, tmp);
	set_row(cube->cube[U], 0, tmp, TRUE);
	free(tmp);
}

void	turn_r(t_cube *cube, int reverse)
{
	char tmpcube[6][9];
	char *tmp;

	ft_memcpy(&tmpcube, &cube->cube, sizeof(cube->cube));
	rotate_face(cube, R, reverse, tmpcube);
	tmp = (char*)malloc(sizeof(char) * 3);
	if (!tmp)
	{
		ft_putstr("Error: not enough memory.\n");
		exit(EXIT_FAILURE);
	}
	if (reverse == FALSE)
	{
		get_col(tmpcube[U], 2, tmp);
		set_col(cube->cube[B], 0, tmp, TRUE);
		get_col(tmpcube[B], 0, tmp);
		set_col(cube->cube[D], 2, tmp, TRUE);
		get_col(tmpcube[D], 2, tmp);
		set_col(cube->cube[F], 2, tmp, FALSE);
		get_col(tmpcube[F], 2, tmp);
		set_col(cube->cube[U], 2, tmp, FALSE);
		free(tmp);
		return ;
	}
	get_col(tmpcube[B], 0, tmp);
	set_col(cube->cube[U], 2, tmp, TRUE);
	get_col(tmpcube[D], 2, tmp);
	set_col(cube->cube[B], 0, tmp, TRUE);
	get_col(tmpcube[F], 2, tmp);
	set_col(cube->cube[D], 2, tmp, FALSE);
	get_col(tmpcube[U], 2, tmp);
	set_col(cube->cube[F], 2, tmp, FALSE);
	free(tmp);
}

void	turn_l(t_cube *cube, int reverse)
{
	char tmpcube[6][9];
	char *tmp;

	ft_memcpy(&tmpcube, &cube->cube, sizeof(cube->cube));
	rotate_face(cube, L, reverse, tmpcube);
	tmp = (char*)malloc(sizeof(char) * 3);
	if (!tmp)
	{
		ft_putstr("Error: not enough memory.\n");
		exit(EXIT_FAILURE);
	}
	if (reverse == FALSE)
	{
		get_col(tmpcube[B], 2, tmp);
		set_col(cube->cube[U], 0, tmp, TRUE);
		get_col(tmpcube[D], 0, tmp);
		set_col(cube->cube[B], 2, tmp, TRUE);
		get_col(tmpcube[F], 0, tmp);
		set_col(cube->cube[D], 0, tmp, FALSE);
		get_col(tmpcube[U], 0, tmp);
		set_col(cube->cube[F], 0, tmp, FALSE);
		free(tmp);
		return ;
	}
	get_col(tmpcube[U], 0, tmp);
	set_col(cube->cube[B], 2, tmp, TRUE);
	get_col(tmpcube[B], 2, tmp);
	set_col(cube->cube[D], 0, tmp, TRUE);
	get_col(tmpcube[D], 0, tmp);
	set_col(cube->cube[F], 0, tmp, FALSE);
	get_col(tmpcube[F], 0, tmp);
	set_col(cube->cube[U], 0, tmp, FALSE);
	free(tmp);
}

void	turn_u(t_cube *cube, int reverse)
{
	char tmpcube[6][9];
	char *tmp;

	ft_memcpy(&tmpcube, &cube->cube, sizeof(cube->cube));
	rotate_face(cube, U, reverse, tmpcube);
	tmp = (char*)malloc(sizeof(char) * 3);
	if (!tmp)
	{
		ft_putstr("Error: not enough memory.\n");
		exit(EXIT_FAILURE);
	}
	if (reverse == FALSE)
	{
		get_row(tmpcube[R], 0, tmp);
		set_row(cube->cube[F], 0, tmp, FALSE);
		get_row(tmpcube[B], 0, tmp);
		set_row(cube->cube[R], 0, tmp, FALSE);
		get_row(tmpcube[L], 0, tmp);
		set_row(cube->cube[B], 0, tmp, FALSE);
		get_row(tmpcube[F], 0, tmp);
		set_row(cube->cube[L], 0, tmp, FALSE);
		free(tmp);
		return ;
	}
	get_row(tmpcube[F], 0, tmp);
	set_row(cube->cube[R], 0, tmp, FALSE);
	get_row(tmpcube[R], 0, tmp);
	set_row(cube->cube[B], 0, tmp, FALSE);
	get_row(tmpcube[B], 0, tmp);
	set_row(cube->cube[L], 0, tmp, FALSE);
	get_row(tmpcube[L], 0, tmp);
	set_row(cube->cube[F], 0, tmp, FALSE);
	free(tmp);
}

void	turn_d(t_cube *cube, int reverse)
{
	char tmpcube[6][9];
	char *tmp;

	ft_memcpy(&tmpcube, &cube->cube, sizeof(cube->cube));
	rotate_face(cube, D, reverse, tmpcube);
	tmp = (char*)malloc(sizeof(char) * 3);
	if (!tmp)
	{
		ft_putstr("Error: not enough memory.\n");
		exit(EXIT_FAILURE);
	}
	if (reverse == FALSE)
	{
		get_row(tmpcube[F], 2, tmp);
		set_row(cube->cube[R], 2, tmp, FALSE);
		get_row(tmpcube[R], 2, tmp);
		set_row(cube->cube[B], 2, tmp, FALSE);
		get_row(tmpcube[B], 2, tmp);
		set_row(cube->cube[L], 2, tmp, FALSE);
		get_row(tmpcube[L], 2, tmp);
		set_row(cube->cube[F], 2, tmp, FALSE);
		free(tmp);
		return ;
	}
	get_row(tmpcube[R], 2, tmp);
	set_row(cube->cube[F], 2, tmp, FALSE);
	get_row(tmpcube[B], 2, tmp);
	set_row(cube->cube[R], 2, tmp, FALSE);
	get_row(tmpcube[L], 2, tmp);
	set_row(cube->cube[B], 2, tmp, FALSE);
	get_row(tmpcube[F], 2, tmp);
	set_row(cube->cube[L], 2, tmp, FALSE);
	free(tmp);
}