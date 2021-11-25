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

/*
 *	Gets the right cube in place if it's only 1 rotation away from being there
*/
void		    align_in_one_rotation(t_cube *rubik)
{
	if (rubik->cube[R][UP] == F && rubik->cube[U][MIDDLE_RIGHT] == U)
		add_move(rubik, "U");
	if (rubik->cube[L][UP] == F && rubik->cube[U][MIDDLE_LEFT] == U)
		add_move(rubik, "U'");
	if (rubik->cube[B][UP] == F && rubik->cube[U][UP] == U)
		add_move(rubik, "U2");
	if (rubik->cube[D][MIDDLE_RIGHT] == F && rubik->cube[R][DOWN] == R)
		add_move(rubik, "R");
	if (rubik->cube[U][MIDDLE_RIGHT] == F && rubik->cube[R][UP] == R)
		add_move(rubik, "R'");
	if (rubik->cube[B][MIDDLE_LEFT] == F && rubik->cube[R][MIDDLE_RIGHT] == R)
		add_move(rubik, "R2");
	if (rubik->cube[U][MIDDLE_LEFT] == F && rubik->cube[L][UP] == L)
		add_move(rubik, "L");
	if (rubik->cube[D][MIDDLE_LEFT] == F && rubik->cube[L][DOWN] == L)
		add_move(rubik, "L'");
	if (rubik->cube[B][MIDDLE_RIGHT] == F && rubik->cube[L][MIDDLE_LEFT] == L)
		add_move(rubik, "L2");
	if (rubik->cube[L][DOWN] == F && rubik->cube[D][MIDDLE_LEFT] == D)
		add_move(rubik, "D");
	if (rubik->cube[R][DOWN] == F && rubik->cube[D][MIDDLE_RIGHT] == D)
		add_move(rubik, "D'");
	if (rubik->cube[B][DOWN] == F && rubik->cube[D][DOWN] == D)
		add_move(rubik, "D2");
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