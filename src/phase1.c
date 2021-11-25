#include "../head/rubik.h"

static int		is_phase_1_done(char cube[6][9])
{
    return (cube[F][MIDDLE] != cube[F][MIDDLE_LEFT] &&
            cube[F][MIDDLE] != cube[F][MIDDLE_RIGHT] &&
            cube[F][MIDDLE] != cube[F][UP] &&
            cube[F][MIDDLE] != cube[F][DOWN] &&
            cube[U][DOWN] != cube[F][UP] &&
            cube[D][UP] != cube[F][DOWN] &&
            cube[L][MIDDLE_RIGHT] != cube[F][MIDDLE_LEFT] &&
            cube[R][MIDDLE_LEFT] != cube[F][MIDDLE_RIGHT]);
}

void		    align_in_one_rotation(t_cube *rubik)
{
	if (rubik->cube[R][UP] == rubik->cube[F][MIDDLE] && rubik->cube[U][MIDDLE_RIGHT] == rubik->cube[U][MIDDLE])
	{
		ft_putstr("turn up the heat");
		turn_u(rubik, FALSE);
	}
}

void			solve_phase_1(t_cube *rubik)
{
    t_coord	coords;

	coords.face = is_phase_1_done(rubik->cube);
    //while (!is_phase_1_done(rubik->cube))
    //{
        align_in_one_rotation(rubik);
    //}
}