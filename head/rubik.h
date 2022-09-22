/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rubik.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/26 13:45:28 by sderet            #+#    #+#             */
/*   Updated: 2022/03/17 18:37:29 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RUBIK_H
# define RUBIK_H

# include "../libft/libft.h"
# include <stdlib.h>

# define BLUE			0
# define RED			1
# define YELLOW			2
# define GREEN			3
# define ORANGE			4
# define WHITE			5

# define F				0
# define R				1
# define U				2
# define B				3
# define L				4
# define D				5

# define UP_LEFT		0
# define UP				1
# define UP_RIGHT		2
# define MIDDLE_LEFT	3
# define MIDDLE			4
# define MIDDLE_RIGHT	5
# define DOWN_LEFT		6
# define DOWN			7
# define DOWN_RIGHT		8

# define TRUE			1
# define FALSE			0

typedef struct	s_cube
{
	char	cube[6][9];
	void	(*turning_functions[6]) (struct s_cube*, int);
	char	moves[6];

	char	move_list[350][3];
	int		move_list_size;

	int		lr_order[4];
	int		ud_order[4];
	int		fb_order[4];

	int		corner[2];
	int		side[2];
}				t_cube;

typedef struct	s_rel_cubie
{
	int		start;
	int		face;
	int		cubie;
}				t_rel_cubie;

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

void			add_move_by_side_number(t_cube *rubik, int move, int how_many);
void			add_move(t_cube *rubik, char *move);

void			print_cube(char cube[6][9]);
void			print_moves(t_cube *rubik);

int				get_turn_direction(int origin, int destination, int order[4]);
int				get_position_turned(int origin, int how_many, int order[4]);


int				is_phase_3_done(char cube[6][9]);
int				is_phase_4_done(char cube[6][9]);
int				is_phase_5_done(char cube[6][9]);

void			solve_phase_1(t_cube *rubik);
void			solve_phase_2(t_cube *rubik);
void			solve_phase_3(t_cube *rubik);
void			solve_phase_4(t_cube *rubik);
void			solve_phase_5(t_cube *rubik);
void			solve_phase_6(t_cube *rubik);
void			solve_phase_7(t_cube *rubik);

void			solve_f2l(t_cube *rubik);

int				is_f2l_done(char cube[6][9]);

#endif