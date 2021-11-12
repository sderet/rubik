#include "../head/rubik.h"

void	get_row(char face[9], int index, char *row)
{
	row[0] = face[(index * 3)];
	row[1] = face[(index * 3) + 1];
	row[2] = face[(index * 3) + 2];
}

void	get_col(char face[9], int index, char *col)
{
	col[0] = face[index];
	col[1] = face[index + 3];
	col[2] = face[index + 6];
}

void set_row(char face[9], int index, char *to_set, int reverse)
{
	face[(index * 3) + 1] = to_set[1];
	if (reverse == FALSE)
	{
		face[(index * 3)] = to_set[0];
		face[(index * 3) + 2] = to_set[2];
	}
	else
	{
		face[(index * 3)] = to_set[2];
		face[(index * 3) + 2] = to_set[0];
	}
}

void set_col(char face[9], int index, char *to_set, int reverse)
{
	face[index + 3] = to_set[1];
	if (reverse == FALSE)
	{
		face[index] = to_set[0];
		face[index + 6] = to_set[2];
	}
	else
	{
		face[index] = to_set[2];
		face[index + 6] = to_set[0];
	}
}