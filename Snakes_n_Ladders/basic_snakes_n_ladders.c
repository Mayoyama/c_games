// My game

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define RED   "\033[1;31m"
#define BLUE  "\033[1;34m"
#define YELLOW  "\033[1;33m"
#define ORANGE "\033[38;5;208m"
#define GREEN  "\033[1;32m"
#define PURPLE "\033[1;35m"
#define RESET  "\033[0m"

//Global variables
int	player1 = 1;
int player2 = 1;
int nowplayer = 1;

//dice roll
int	dice_roll(void)
{
	return (rand() % 6 + 1); 
}

char	*currentplayer(int player)
{
	if (player == 1)
		return ("Player One");
	if (player == 2)
		return ("Player Two");
	else
		return ("Error: Player count is wrong");	
}

int	*make_board(void)
{
	int i;
	int *board;
	
	board = malloc(sizeof(int) * 101);
	if (board == NULL)
		return (NULL);
	i = 1;
	while (i <= 100)
	{
		board[i] = i;
		i++;
	}
	//Snakes & Ladders
	//Value >100 = Ladders
	//Value < 0 = Snake
	board[3] = 110;
	board[11] = -105;
	board[20] = 133;
	board[26] = 144;
	board[39] = -116;
	board[37] = 142;
	board[47] = 155;
	board[56] = -146;
	board[63] = -157;
	board[72] = -159;
	board[76] = 183;
	board[80] = -164;
	board[83] = 187;
	board[88] = 194;
	board[95] = -186;
	board[99] =	 -185;
	return (board);
}

void	board_to_screen(int *board)
{
	int 	i;
	int		j;
	int		row;
	int 	destination;
	int 	jump;
	
	i = 100;
	row = 0;
	
	while (row < 10 && i > 0)
	{
		if (row % 2 == 0)
		{
			j = 0;
			while (i > 0 && j < 10)
			{
				if (player1 == i - j && player2 == i - j)
					printf(PURPLE " P1P2" RESET);
				else if (player1 == i - j)
					printf(BLUE "  P1" RESET " ");
				else if (player2 == i - j)
					printf(ORANGE "  P2" RESET 	" ");
				else
				{
					if (board[i - j] < 0)
					{
						destination = abs(board[i - j]) - 100;
						jump = destination - (i - j);
						printf(RED "%4d " RESET, jump);
					}
					else if (board[i - j] > 100)
					{
						destination = board[i - j] - 100;
						jump = destination - (i - j);
						printf(GREEN " +%2d " RESET, jump);
					}
					else
						printf("%4d ", board[i - j]);
						
				}
				j++;
			}
			printf("\n\n");
			row++;
			i -= 19;
		}
		else if (row % 2 != 0)
		{
			j = 0;
			while (i > 0 && j < 10)
			{
				if (player1 == i + j && player2 == i + j)
					printf(PURPLE " P1P2" RESET);
				else if (player1 == i + j)
					printf(BLUE "  P1" RESET " ");
				else if (player2 == i + j)
					printf(ORANGE "  P2" RESET 	" ");
				else
				{
					if (board[i + j] < 0)
					{
						destination = abs(board[i + j]) - 100;
						jump = destination - (i + j);
						printf(RED "%4d " RESET, jump);
					}
					else if (board[i + j] > 100)
					{
						destination = board[i + j] - 100;
						jump = destination - (i + j);
						printf(GREEN " +%2d " RESET, jump);
					}
					else
						printf("%4d ", board[i + j]);
				}
				j++;
			}
			i -= 1;
			row++;
			printf("\n\n");
		}
	}
}

int main (void)
{
	int		*board;
	int		dice;
	int		winner;
	int		pos;
	
	winner = 0;
	srand(time(0));
	board = make_board();
	
	while (!winner)
	{
		for(int i = 0; i < 50; i++) printf("\n");
		printf("          Welcome to Snakes and Ladders\n\n\n");
		board_to_screen(board);
		printf("\n\nPress Enter to roll the dice for %s\n", currentplayer(nowplayer));
		while (getchar() != '\n');
		dice = dice_roll();
		printf ("%s rolled a %d\n", currentplayer(nowplayer), dice);
		if (nowplayer == 1)
		{
			player1 += dice;
			if (player1 > 100) player1 = 100;
			pos  = board[player1];
			if (pos < 0)
			{
				printf("\nOh No! You landed on a snake. Go back" RED " %d " RESET "spaces!\n", (pos + 100 + player1));
				player1 = abs(pos) - 100;
				
			}
			else if (pos > 100)
			{
				printf("\nNice! You climb a ladder. You advance" GREEN " %d " RESET "spaces!\n", (pos - 100 - player1));
				player1 = pos - 100;
				
			}
			if (player1 >= 100)
			{
				for(int i = 0; i < 50; i++) printf("\n");
				board_to_screen(board);
				printf("\n" YELLOW "************************************" RESET);
				printf("\n %s wins!! Congratulations!", currentplayer(nowplayer));
				printf("\n" YELLOW "************************************" RESET "\n\n");
				winner = 1;
			}
			else
				nowplayer = 2;
		}
		else if (nowplayer == 2)
		{
			player2 += dice;
			if (player2 > 100) player2 = 100;
			pos  = board[player2];
			if (pos < 0)
			{
				printf("\nOh No! You landed on a snake. Go back" RED " %d " RESET "spaces!\n", (pos + 100 + player2));
				player2 = abs(pos) - 100;
				
			}
			else if (pos > 100)
			{
				printf("\nNice! You climb a ladder. You advance" GREEN " %d " RESET "spaces!\n", (pos - 100 - player2));
				player2 = pos - 100;
				
			}
			if (player2 >= 100)
			{
				for(int i = 0; i < 50; i++) printf("\n");
				board_to_screen(board);
				printf("\n" YELLOW "************************************" RESET);
				printf("\n %s wins!! Congratulations!", currentplayer(nowplayer));
				printf("\n" YELLOW "************************************" RESET "\n\n");
				winner = 1;
			}
			else			
				nowplayer = 1;
		}
		printf("Press ENTER to continue");
		//getchar();
		while (getchar() != '\n');
	
	}
	free(board);
	return (0);
}