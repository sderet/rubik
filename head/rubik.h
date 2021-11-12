

#ifndef RUBIK_H
# define RUBIK_H

# include "../libft/libft.h"
# include <stdlib.h>

# define BLUE 0
# define RED 1
# define YELLOW 2
# define GREEN 3
# define ORANGE 4
# define WHITE 5

# define F 0
# define R 1
# define U 2
# define B 3
# define L 4
# define D 5

# define TRUE 1
# define FALSE 0

typedef struct	s_cube
{
	char	cube[6][9];
	void	(*turning_functions[6]) (struct s_cube*, int);
	char	moves[6];
}				t_cube;

void			get_row(char face[9], int index, char *row);
void			get_col(char face[9], int index, char *col);

void			set_row(char face[9], int index, char *to_set, int reverse);
void 			set_col(char face[9], int index, char *to_set, int reverse);

void			rotate_face(t_cube *cube, int face, int reverse, char tmpcube[6][9]);

void			turn_f(t_cube *cube, int reverse);
void			turn_b(t_cube *cube, int reverse);
void			turn_r(t_cube *cube, int reverse);
void			turn_l(t_cube *cube, int reverse);
void			turn_u(t_cube *cube, int reverse);
void			turn_d(t_cube *cube, int reverse);


#endif