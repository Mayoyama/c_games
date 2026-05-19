#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#define HOME "\033[H\033[J"
#define RED "\033[1;31m"
#define BLUE "\033[1;34m"
#define ORANGE "\033[38;5;208m"
#define RESET "\033[0m"

void	rollback_mem(int i, char** board)
{
	while (i >= 0)
	{
		free(board[i]);
		i--;
	}
	free(board);
}

char	**initialise_board(char** board)
{
	int		i;
	int		j;

	i = 0;
	while (i < 3)
	{
		j = 0;
		while (j < 3)
		{
			board[i][j] = '-';
			j++;
		}
		board[i][j] = '\0';
		i++;
	}
	return (board);
}

char	**create_board(void)
{
	char	**board;
	int		i;

	board = malloc(sizeof(char *) * 3);
	if (!board)
	{
		write(2, "Board memory allocation failed\n", 31);
		return (NULL);
	}
	else
	{
		i = 0;
		while (i < 3)
		{
			board[i] = malloc(sizeof(char) * (3 + 1));
			if (!board[i])
			{
				rollback_mem((i - 1), board);
				return (NULL);
			}
			i++;
		}
	}
	initialise_board(board);
	return (board);
}

int *square(void)
{
	int	*spots;
	int	i;

	spots = malloc(sizeof(int) * (9));
	if (!spots)
	{
		write(2, "Square memory allocation failed\n", 32);
		return (NULL);
	}
	i = 0;
	while (i < 9)
	{
		spots[i] = 0;
		i++;
	}
	return (spots);
}

int	is_square_used(int *square, int box)
{
	if (box < 1 || box > 9)
		return (1);
	if (square[box -1] == 0)
	{
		square[box -1] = 1;
		return (0);
	}
	return(1);
}

void	print_board(char **board, char **color)
{
	int		i;
	int		j;
	int		k;

	i = 0;
	k = 0;
	printf(HOME);
	while (i < 3)
	{
		printf("           |           |           \n");
		j = 0;
		while (j < 3)
		{
			if (j < 2)
			{
				if (board[i][j] == 'O')
					printf("     %s%c%s     |", color[0], board[i][j], color[2]);
				else if (board[i][j] == 'X')
					printf("     %s%c%s     |", color[1], board[i][j], color[2]);
				else
					printf("     %c     |", board[i][j]);
			}
			else
			{
				if (board[i][j] == 'O')
					printf("     %s%c%s\n", color[0], board[i][j], color[2]);
				else if (board[i][j] == 'X')
					printf("     %s%c%s\n", color[1], board[i][j], color[2]);
				else
					printf("     %c\n", board[i][j]);
			}
			j++;
		}
		printf("          %d|          %d|          %d\n", k + 1, k + 2, k +3);
		k += 3;
		if (i < 2)
			printf("-----------|-----------|-----------\n");
		i++;
	}
}

int		get_player_square(int *square_used)
{
	char	c;
	char	trash;

	while (1)
	{
		printf("Input a number between 1-9: ");
		if (read(0, &c, 1) <= 0)
			return (-1);
		if (c != '\n')
		{
			trash = '\0';
			while (trash != '\n')
				if (read(0, &trash, 1) <= 0)
					break;
			if (c >= '1' && c <= '9')
			{
				if (!is_square_used(square_used, c - '0'))
					return (c - '0');
				else
					printf("Square already occupied. Try a different square.\n");
			}
			else
				printf("Invalid input. Try again.\n");
		}
	}
}

char	**x_or_o(char **board, int box, char xo)
{
	int	i;
	int	j;
	int	k;

	i = 0;
	k = 0;
	while (i < 3)
	{
		j = 0;
		while (j < 3)
		{
			if (k == box - 1)
			{
				board[i][j] = xo;
				return (board);
			}
			j++;
			k++;
		}
		i++;
	}
	return (board);
}

int		win_check(char **board, char *xo, int player)
{
	int i;
	int j;

	i = 0;
	j = 0;
	if (board[i][j] == xo[player] && board[i + 1][j + 1] == xo[player] && board[i + 2][j + 2] == xo[player])
		return (1);
	if (board[i+2][j] == xo[player] && board[i + 1][j + 1] == xo[player] && board[i][j+2] == xo[player])
		return (1);
	while (i < 3)
	{
		if (board[i][j] == xo[player] && board[i][j + 1] == xo[player] && board[i][j + 2] == xo[player])
			return (1);
		i++;
	}
	i = 0;
	while (j < 3)
	{
		if (board[i][j] == xo[player] && board[i + 1][j] == xo[player] && board[i + 2][j] == xo[player])
			return (1);
		j++;
	}
	return (0);
}

int	is_a_draw(int *square_used)
{
	int i;
	int max;

	i = 0;
	max = 0;
	while (i < 9)
	{
		if (square_used[i] == 1)
			max++;
		i++;
	}
	if (max == 9)
		return (1);
	return (0);
}

void	handle_gameplay(char** board, int *square_used)
{
	int		player;
	int		turn[2];
	int		winner;
	int		box;
	char	xo[2];
	char	*color[3];

	player = 0;
	turn[0] = 1;
	turn[1] = 2;
	xo[0] = 'O';
	xo[1] = 'X';
	color[0] = BLUE;
	color[1] = RED;
	color[2] = RESET;
	winner = 0;
	while (!winner)
	{
		print_board(board, color);
		printf("\n%sPlayer %d%s, which square will you choose?\n", color[player], turn[player], color[2]);
		box = get_player_square(square_used);
		if (box == -1)
			break;
		x_or_o(board, box, xo[player]);
		if (win_check(board, xo, player))
		{
			print_board(board, color);
			printf("\n%sPlayer %d%s wins!\n", color[player], turn[player], color[2]);
			winner = 1;
		}
		else if (is_a_draw(square_used))
		{
			print_board(board, color);
			printf(ORANGE"\nIt's a draw!\n"RESET);
			winner = 1;
		}
		else
			player = (player + 1) % 2;
	}
}

int main(void)
{
	char	**board;
	int		*square_used;

	board = create_board();
	if (!board)
		return(1);
	square_used = square();
	if (!square_used)
	{
		rollback_mem(2, board);
		return (1);
	}
	handle_gameplay(board, square_used);


	rollback_mem(2, board);
	free(square_used);
	return (0);
}