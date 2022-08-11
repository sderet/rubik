/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   f2l.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <sderet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/16 19:16:32 by sderet            #+#    #+#             */
/*   Updated: 2022/03/17 17:57:42 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../head/rubik.h"
#include <stdio.h>

int u[3] = {0, 3, 6};
int r[3] = {0, 1, 2};
int d[3] = {2, 5, 8};
int l[3] = {6, 7, 8};

// represents which cubies will be on the right of any one side
// (going by fb order)

int current_side_cubies[4][3] = {
	{2, 5, 8},
	{8, 7, 6},
	{6, 3, 0},
	{0, 1, 2} };

// represents which cubies will be on the left of any one side
// (going by fb order)

int next_side_cubies[4][3] = {
	{0, 3, 6},
	{2, 1, 0},
	{8, 5, 2},
	{6, 7, 8} };

// represents the cubies on the back for any one side
// (from left to right, top to bottom)
// (going by fb order)

int back_cubies[4][9] = {
	{8, 7, 6, 5, 4, 3, 2, 1, 0},
	{2, 5, 8, 1, 4, 7, 0, 3, 6},
	{0, 1, 2, 3, 4, 5, 6, 7, 8},
	{6, 3, 0, 7, 4, 1, 8, 5, 2} };

int front_corners[4] = {
	2,
	8,
	6,
	0 };

int current_side_side_cubies[4] = {
	1,
	5,
	7,
	3 };

void		get_corner_cubie(t_cube *rubik, int initial_side) {
	int initial_next_side;
	int i;
	int j;
	int current_side;
	int next_side;

	int number_of_matches;

	rubik->corner[0] = -1;
	rubik->corner[1] = -1;
	initial_next_side = get_position_turned(initial_side, 1, rubik->fb_order);
	i = 0;
	while (i < 4)
	{
		current_side = rubik->fb_order[i];
		next_side = (i == 3 ? rubik->fb_order[0] : rubik->fb_order[i + 1]);
		j = 0;
		number_of_matches = 0;
		while (j < 2 && number_of_matches < 3)
		{
			number_of_matches = ((rubik->cube[current_side][current_side_cubies[i][j * 2]] == initial_side ||
								rubik->cube[current_side][current_side_cubies[i][j * 2]] == initial_next_side ||
								rubik->cube[current_side][current_side_cubies[i][j * 2]] == F) +
								(rubik->cube[next_side][next_side_cubies[i == 3 ? 0 : i + 1][j * 2]] == initial_side ||
								rubik->cube[next_side][next_side_cubies[i == 3 ? 0 : i + 1][j * 2]] == initial_next_side ||
								rubik->cube[next_side][next_side_cubies[i == 3 ? 0 : i + 1][j * 2]] == F) +
								(j == 0 ? rubik->cube[B][back_cubies[i][8]] == initial_side ||
								rubik->cube[B][back_cubies[i][8]] == initial_next_side ||
								rubik->cube[B][back_cubies[i][8]] == F :
								rubik->cube[F][front_corners[i]] == initial_side ||
								rubik->cube[F][front_corners[i]] == initial_next_side ||
								rubik->cube[F][front_corners[i]] == F)
								);
			j++;
		}
		if (number_of_matches == 3 && initial_side == current_side)
		{
			rubik->corner[0] = i;
			rubik->corner[1] = (j == 2 ? FALSE : TRUE);
			return ;
		}
		i++;
	}
}

void		get_side_cubie(t_cube *rubik, int initial_side) {
	int initial_next_side;
	int i;
	int current_side;
	int next_side;

	int is_back;

	int number_of_matches;

	rubik->side[0] = -1;
	rubik->side[1] = -1;
	initial_next_side = get_position_turned(initial_side, 1, rubik->fb_order);
	i = 0;
	while (i < 4)
	{
		is_back = FALSE;
		current_side = rubik->fb_order[i];
		next_side = (i == 3 ? rubik->fb_order[0] : rubik->fb_order[i + 1]);
		number_of_matches = 0;
		number_of_matches = ((rubik->cube[current_side][current_side_cubies[i][1]] == initial_side ||
							rubik->cube[current_side][current_side_cubies[i][1]] == initial_next_side) +
							(rubik->cube[next_side][next_side_cubies[i == 3 ? 0 : i + 1][1]] == initial_side ||
							rubik->cube[next_side][next_side_cubies[i == 3 ? 0 : i + 1][1]] == initial_next_side)
							);
		if (number_of_matches != 2)
		{
			number_of_matches = 0;
			number_of_matches = ((rubik->cube[current_side][current_side_side_cubies[i]] == initial_side ||
								rubik->cube[current_side][current_side_side_cubies[i]] == initial_next_side) +
								(rubik->cube[B][back_cubies[i][7]] == initial_side ||
								rubik->cube[B][back_cubies[i][7]] == initial_next_side)
								);
			is_back = TRUE;
		}
		if (number_of_matches == 2)
		{
			rubik->side[0] = i;
			rubik->side[1] = is_back;
			return ;
		}
		i++;
	}
}

/**
 *	U = B
 *	D = F
 *	F = current side
 *	R = next side
 *	B = current side's opposite
 *	L = previous side
 *
 *	d = B -> everything - 1
 *	u = F -> everything + 1
 *
 *  y = everything + 1
**/

void		execute_f2l(t_cube *rubik, int initial_side) {
	int is_corner_back;
	int is_side_back;

	int next_initial_side;

	int current_side;
	int current_corner;

	int current;
	int next;
	int opposite;
	int previous;

	int i;
	int j;
	int couldnt_find;

	couldnt_find = FALSE;
	current_corner = rubik->fb_order[rubik->corner[0]];
	current_side = rubik->fb_order[rubik->side[0]];
	current = current_corner;
	next = get_position_turned(current_corner, 1, rubik->fb_order);
	opposite = get_position_turned(current_corner, 2, rubik->fb_order);
	previous = get_position_turned(current_corner, -1, rubik->fb_order);
	is_corner_back = rubik->corner[1];
	is_side_back = rubik->side[1];
	next_initial_side = get_position_turned(initial_side, 1, rubik->fb_order);
	printf("f2l can be executed!\n");
	printf("initial side: %d, current corner: %d, current side: %d, corner[0]: %d, side[0]: %d\n", initial_side, current_corner, current_side, rubik->corner[0], rubik->side[0]);
	printf("current corner: %d\n", rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][0]]);
	//if corner = back and side = back
	if (is_corner_back == TRUE && is_side_back == TRUE)
	{
		printf("corner back, side back\n");
		//if corner F facing current front
		if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][0]] == F)
		{
			//if side's current side facing outside (and not back)
			if (rubik->cube[current_side][current_side_side_cubies[rubik->side[0]]] == initial_side)
			{
				printf("F facing current, side facing outside\n");
				printf("numbers: %d %d %d %d\n", current_corner, current_side, rubik->corner[0], rubik->side[0]);
				printf("current corner: %d\n", rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][0]]);

				int positions_list[4] = {current, next, opposite, previous};
				int moves_list[4][17] = {
					{8, B, 1, current, -1, B, 1, current, 1, B, -1, current, -1, B, 1, current, 1},
					{8, B, -1, next, 1, B, 2, next, -1, B, 1, current, -1, B, -1, current, 1},
					{8, B, 1, current, -1, B, -1, current, 1, B, -1, current, -1, B, -1, current, 1},
					{3, current, -1, B, -1, current, 1}
				};

				// d R'       U R       U' R'       U R
				// B current' B current B' current' B current
				
				// U' R    U2 R'    d R'       U' R
				// B' next B2 next' B current' B' current

				// d R'       U' R       U' R'       U' R
				// B current' B' current B' current' B' current
				
				// y' R'       U' R
				//    current' B' current

				i = 0;
				while (i < 4)
				{
					if (positions_list[i] == current_side)
					{
						j = 0;
						while (j < moves_list[i][0])
						{
							add_move_by_side_number(rubik, moves_list[i][(j * 2) + 1], moves_list[i][(j * 2) + 2]);
							j++;
						}
					}
					i++;
				}

			}

			//if side's next side facing outside
			else if (rubik->cube[current_side][current_side_side_cubies[rubik->side[0]]] == next_initial_side)
			{
				printf("F facing current, side facing back\n");
				printf("numbers: %d %d %d %d\n", current_corner, current_side, rubik->corner[0], rubik->side[0]);
				printf("current corner: %d\n", rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][0]]);

				int positions_list[4] = {current, next, opposite, previous};
				int moves_list[4][17] = {
					{7, current, -1, B, 1, current, 1, B, 2, next, 1, B, 1, next, -1},
					{4, B, 1, next, 1, B, -1, next, -1},
					{8, B, -1, next, 1, B, 1, next, -1, B, 2, next, 1, B, -1, next, -1},
					{8, B, -1, next, 1, B, 2, next, -1, B, 2 , next, 1, B, -1, next, -1}
				};

				// y' R'       U R       U' d' R    U R'
				//    current' B current B2    next B next'
				
				// U R    U' R'
				// B next B' next'

				// U' R    U R'    U2 R    U' R'
				// B' next B next' B2 next B' next'
				
				// U' R    U2 R'    U2 R    U' R'
				// B' next B2 next' B2 next B' next'

				i = 0;
				while (i < 4)
				{
					if (positions_list[i] == current_side)
					{
						j = 0;
						while (j < moves_list[i][0])
						{
							add_move_by_side_number(rubik, moves_list[i][(j * 2) + 1], moves_list[i][(j * 2) + 2]);
							j++;
						}
					}
					i++;
				}

			}
		}
		//if corner F facing next
		else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][0]] == current_corner)
		{
			//if side's current side facing outside (and not back)
			if (rubik->cube[current_side][current_side_side_cubies[rubik->side[0]]] == initial_side)
			{
				printf("F facing next, side facing outside\n");

				int positions_list[4] = {current, next, opposite, previous};
				int moves_list[4][17] = {
					{4, current, 1, next, -1, current, -1, next, 1},
					{7, next, 1, B, -1, next, -1, B, 2, current, -1, B, -1, current, 1},
					{4, next, -1, current, 1, next, 1, current, -1},
					{8, B, 1, current, -1, B, -1, current, 1, B, 2, current, -1, B, 1, current, 1}
				};

				// F       R'    F'       R
				// current next' current' next
				
				// R    U' R'    U2 F'       U' F
				// next B' next' B2 current' B' current

				// R'    F       R    F'
				// next' current next current'
				
				// y' U R'       U' R       U2 R'       U R
				//    B current' B' current B2 current' B current

				i = 0;
				while (i < 4)
				{
					if (positions_list[i] == current_side)
					{
						j = 0;
						while (j < moves_list[i][0])
						{
							add_move_by_side_number(rubik, moves_list[i][(j * 2) + 1], moves_list[i][(j * 2) + 2]);
							j++;
						}
					}
					i++;
				}
			}
			//if side's next side facing outside
			else if (rubik->cube[current_side][current_side_side_cubies[rubik->side[0]]] == next_initial_side)
			{
				printf("F facing next, side facing up\n");

				int positions_list[4] = {current, next, opposite, previous};
				int moves_list[4][17] = {
					{7, next, -1, B, 2, next, 2, B, 1, next, 2, B, 1, next, 1},
					{8, B, -1, next, 1, B, -1, next, -1, B, 1, next, 1, B, 1, next, -1},
					{3, next, 1, B, 1, next, -1},
					{8, B, -1, next, 1, B, 1, next, -1, B, 1, next, 1, B, 1, next, -1}
				};
				// R'    U2 R2    U R2    U R
				// next' B2 next2 B next2 B next
				
				// U' R    U' R'    U R    U R'
				// B' next B' next' B next B next'

				// R    U R'
				// next B next'
				
				// U' R    U R'    U R    U R'
				// B' next B next' B next B next'

				i = 0;
				while (i < 4)
				{
					if (positions_list[i] == current_side)
					{
						j = 0;
						while (j < moves_list[i][0])
						{
							add_move_by_side_number(rubik, moves_list[i][(j * 2) + 1], moves_list[i][(j * 2) + 2]);
							j++;
						}
					}
					i++;
				}
			}
		}
		//if corner F facing back
		else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][0]] == next_initial_side)
		{
			//if side's current side facing outside (and not back)
			if (rubik->cube[current_side][current_side_side_cubies[rubik->side[0]]] == initial_side)
			{
				printf("F facing down, side facing outside\n");

				int positions_list[4] = {current, next, opposite, previous};
				int moves_list[4][17] = {
					{7, current, -1, B, 2, current, 1, B, 1, current, -1, B, -1, current, 1},
					{8, B, 2, current, 2, B, 2, current, 1, B, 1, current, -1, B, 1, current, 2},
					{7, current, -1, B, 1, current, 1, B, 2, current, -1, B, -1, current, 1},
					{8, B, -1, current, -1, B, 2, current, 1, B, -1, current, -1, B, 1, current, 1}
				};
				// y' R'       U2 R       U R'       U' R
				//    current' B2 current B current' B' current
				
				// y' U2 R2       U2 R       U R'       U R2
				//    B2 current2 B2 current B current' B current2

				// y' R'       U R       U2 R'       U' R
				//    current' B current B2 current' B' current

				// y' U' R'       U2 R       U' R'       U R
				//    B' current' B2 current B' current' B current

				i = 0;
				while (i < 4)
				{
					if (positions_list[i] == current_side)
					{
						j = 0;
						while (j < moves_list[i][0])
						{
							add_move_by_side_number(rubik, moves_list[i][(j * 2) + 1], moves_list[i][(j * 2) + 2]);
							j++;
						}
					}
					i++;
				}
			}
			//if side's next side facing outside
			else if (rubik->cube[current_side][current_side_side_cubies[rubik->side[0]]] == next_initial_side)
			{
				printf("F facing down, side facing up\n");

				int positions_list[4] = {current, next, opposite, previous};
				int moves_list[4][17] = {
					{8, B, 2, next, 2, B, 2, next, -1, B, -1, next, 1, B, -1, next, 2},
					{7, next, 1, B, 2, next, -1, B, -1, next, 1, B, 1, next, -1},
					{7, B, 1, next, 1 ,B, 2, next, 2, current, 1, next, 1, current, -1},
					{8, B, 2, next, 1, B, 1, next, -1, B, 1, next, 1, B, -1, next, -1}
				};
				// U2 R2    U2 R'    U' R    U' R2
				// B2 next2 B2 next' B' next B' next2
								
				// R    U2 R'    U' R    U R'
				// next B2 next' B' next B next'

				// U R    U2 R2    F       R    F'
				// B next B2 next2 current next current'
								
				// U2 R    U R'    U R    U' R'
				// B2 next B next' B next B' next'
				i = 0;
				while (i < 4)
				{
					if (positions_list[i] == current_side)
					{
						j = 0;
						while (j < moves_list[i][0])
						{
							add_move_by_side_number(rubik, moves_list[i][(j * 2) + 1], moves_list[i][(j * 2) + 2]);
							j++;
						}
					}
					i++;
				}
			}
		}
	}
	//if corner = front and side = back
	else if (is_corner_back == FALSE && is_side_back == TRUE)
	{
		printf("corner front, side back\n");
		//if corner F facing current front
		if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][2]] == F)
		{
			int positions_list[2] = {current, next};
			int moves_list[2][17] = {
				{7, current, -1, B, -1, current, 1, B, 1, current, -1, B, -1, current, 1},
				{7, next, 1, B, -1, next, -1, B, 1, next, 1, B, -1, next, -1},
			};

			// y' R'       U' R       U R'       U' R
			//    current' B' current B current' B' current

			// R    U' R'    U R    U' R'
			// next B' next' B next B' next'

			i = 0;
			while (i < 2)
			{
				if (positions_list[i] == current_side)
				{
					j = 0;
					while (j < moves_list[i][0])
					{
						add_move_by_side_number(rubik, moves_list[i][(j * 2) + 1], moves_list[i][(j * 2) + 2]);
						j++;
					}
				}
				i++;
			}
		}
		else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][2]] == initial_side)
		{
			int positions_list[2] = {current, next};
			int moves_list[2][17] = {
				{8, B, 1, next, 1, B, -1, next, -1 , B, -1, current, -1, B, 1, current, 1},
				{8, B, -1, current, -1, B, 1, current, 1, B, 1, next, 1, B, -1, next, -1},
			};

			// U R    U' R'    d' L'       U L
			// B next B' next' B' current' B current

			// d' L'       U L       d R    U' R'
			// B' current' B current B next B' next'

			i = 0;
			while (i < 2)
			{
				if (positions_list[i] == current_side)
				{
					j = 0;
					while (j < moves_list[i][0])
					{
						add_move_by_side_number(rubik, moves_list[i][(j * 2) + 1], moves_list[i][(j * 2) + 2]);
						j++;
					}
				}
				i++;
			}
		}
		else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][2]] == next_initial_side)
		{
			int positions_list[2] = {current, next};
			int moves_list[2][17] = {
				{7, current, -1, B, 1, current, 1, B, -1, current, -1, B, 1, current, 1},
				{7, next, 1, B, 1, next, -1, B, -1, next, 1, B, 1, next, -1},
			};

			// y' R'       U R       U' R'       U R
			//    current' B current B' current' B current

			// R    U R'    U' R    U R'
			// next B next' B' next B next'

			i = 0;
			while (i < 2)
			{
				if (positions_list[i] == current_side)
				{
					j = 0;
					while (j < moves_list[i][0])
					{
						add_move_by_side_number(rubik, moves_list[i][(j * 2) + 1], moves_list[i][(j * 2) + 2]);
						j++;
					}
				}
				i++;
			}
		}
	}
	else if (is_corner_back == TRUE && is_side_back == FALSE)
	{
		printf("corner back, side front\n");
		if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][0]] == F)
		{
			printf("uh?\n");
			if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][1]] == initial_side)
			{
				printf("corner F, side current\n");
				int moves_list[17] = {
					8, B, -1, next, 1, B, -1, next, -1, B, 2, next, 1, B, -1, next, -1
				};

				// U' R    U' R'    U2 R    U' R'
				// B' next B' next' B2 next B' next'

				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
			else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][1]] == next_initial_side)
			{
				printf("corner F, side next\n");
				int moves_list[17] = {
					8, B, -1, next, 1, B, 1, next, -1, B, 1, current, -1, B, -1, current, 1
				};

				// U' R    U R'    d R'       U' R
				// B' next B next' B current' B' current

				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
		}
		else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][0]] == initial_side)
		{
			if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][1]] == initial_side)
			{
				printf("corner current, side current\n");
				int moves_list[17] = {
					8, B, 1, next, 1, B, 1, next, -1, B, 2, next, 1, B, 1, next, -1
				};

				// U R    U R'    U2 R    U R'
				// B next B next' B2 next B next'

				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
			else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][1]] == next_initial_side)
			{
				printf("corner current, side next\n");
				int moves_list[17] = {
					8, B, 1, current, -1, B, -1, current, 1, B, -1, next, 1, B, 1, next, -1
				};

				//d R'       U' R       d' R    U R'
				//B current' B' current B' next B next'

				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
			else
			{
				couldnt_find = TRUE;
			}
		}
		else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][0]] == next_initial_side)
		{
			if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][1]] == initial_side)
			{
				printf("corner next, side current\n");
				int moves_list[23] = {
					11, next, 1, B, 1, next, -1, B, -1, next, 1 ,B, 1, next, -1, B, -1, next, 1, B, 1, next, -1
				};
				// R    U R'    U' R    U R'    U' R    U R'
				// next B next' B' next B next' B' next B next'
				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
			else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][1]] == next_initial_side)
			{
				printf("corner next, side next\n");
				int moves_list[17] = {
					7, next, 1, B, -1, next, -1, B, 1, current, -1, B, 1, current, 1
				};
				// R    U' R'    d R'       U R
				// next B' next' B current' B current
				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
		}
	}
	else if (is_corner_back == FALSE && is_side_back == FALSE)
	{
		printf("corner front, side front\n");
		if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][2]] == F)
		{
			if (rubik->cube[current_corner][current_side_cubies[2][0]] == initial_side)
			{
				printf("corner F, side current\n");
				int moves_list[23] = {
					11, next, 1, B, -1, next, -1, B, -1, next, 1, B, 1, next, -1, B, 2, next, 1, B, -1, next, -1
				};
				// R    U' R'    U' R    U R'    U2 R    U' R'
				// next B' next' B' next B next' B2 next B' next'
				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
			else if (rubik->cube[current_corner][current_side_cubies[2][0]] == next_initial_side)
			{
				printf("corner F, side next\n");
				int moves_list[23] = {
					11, next, 1, B, -1, next, -1, B, 1, current, -1, B, -1, current, 1, B, -1, current, -1, B, -1, current, 1
				};
				// R    U' R'    d R'       U' R       U' R'       U' R
				// next B' next' B current' B' current B' current' B' current
				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
		}
		else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][2]] == next_initial_side)
		{
			if (rubik->cube[current_corner][current_side_cubies[2][0]] == initial_side)
			{
				printf("corner next, side current\n");
				int moves_list[23] = {
					11, next, 1, B, 1, next, -1, B, 2, next, 1, B, -1, next, -1, B, 1, next, 1, B, 1, next, -1
				};
				// R    U R'    U2 R    U' R'    U R    U R'
				// next B next' B2 next B' next' B next B next'
				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
			else if (rubik->cube[current_corner][current_side_cubies[2][0]] == next_initial_side)
			{
				printf("corner next, side next\n");
				int moves_list[23] = {
					11, next, 1, B, -1, next, -1, B, 2, current, -1, B, -1, current, 1, B, -1, current, -1, B, 1, current, 1
				};
				// R    U' R'    U d R'       U' R       U' R'       U R
				// next B' next' B2  current' B' current B' current' B current
				j = 0;
				while (j < moves_list[0])
				{
					add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
					j++;
				}
			}
		}
		else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][2]] == initial_side &&
				rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][1]] == next_initial_side)
		{
			printf("corner current, side next\n");
			int moves_list[23] = {
				11, next, 1, B, -1, next, -1, B, 1, current, -1, B, 2, current, 1, B, 2, current, -1, B, 1, current, 1
			};
			// R    U' R'    d R'       U2 R       U2 R'       U R
			// next B' next' B current' B2 current B2 current' B current
			j = 0;
			while (j < moves_list[0])
			{
				add_move_by_side_number(rubik, moves_list[(j * 2) + 1], moves_list[(j * 2) + 2]);
				j++;
			}
		}
		else if (rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][2]] == initial_side &&
				rubik->cube[current_corner][current_side_cubies[rubik->corner[0]][1]] == initial_side)
		{
			printf("Side is done\n");
		}
		else {
			printf("bruhium\n");
			add_move_by_side_number(rubik, current_corner, 1);
			add_move_by_side_number(rubik, B, 1);
			add_move_by_side_number(rubik, current_corner, -1);
		}
	}
	if (couldnt_find == TRUE)
	{
		add_move_by_side_number(rubik, next, 1);
		add_move_by_side_number(rubik, B, 1);
		add_move_by_side_number(rubik, next, -1);
	}
}

int		is_f2l_done(char cube[6][9])
{
	int i;

	i = -1;
	while (++i < 9)
		if (cube[F][i] != F || (i < 6 && cube[D][i] != D) ||
			(i > 2 && cube[U][i] != U) ||
			(cube[L][i] != L && i != 0 && i != 3 && i != 6) ||
			(cube[R][i] != R && i != 2 && i != 5 && i != 8))
			return (FALSE);
	return (TRUE);
}

int		check_current_state(t_cube *rubik) {
	int x;
	int i;
	int initial_side;

	i = 0;
	while (is_f2l_done(rubik->cube) == FALSE && i < 15)
	{
		x = 0;
		while (is_f2l_done(rubik->cube) == FALSE && x < 15)
		{
			initial_side = rubik->fb_order[x];
			get_corner_cubie(rubik, initial_side);
			get_side_cubie(rubik, initial_side);
			if (rubik->corner[0] != -1 && rubik->corner[1] != -1 &&
				rubik->side[0] != -1 && rubik->side[1] != -1)
			{
				if (!(rubik->corner[1] == FALSE && rubik->side[1] == FALSE &&
						rubik->cube[initial_side][current_side_cubies[rubik->corner[0]][2]] == initial_side &&
						rubik->cube[initial_side][current_side_cubies[rubik->corner[0]][1]] == initial_side))
					execute_f2l(rubik, initial_side);
				else
					printf("already done\n");
			}
			x++;
		}
		if (is_f2l_done(rubik->cube) == FALSE)
			add_move_by_side_number(rubik, B, 1);
		i++;
	}
	return (0);
}

void			solve_f2l(t_cube *rubik)
{
	check_current_state(rubik);
	if (!is_f2l_done(rubik->cube))
	{
		print_cube(rubik->cube);
		ft_putstr("f2l not done\n");
		exit(EXIT_FAILURE);
	}
}
