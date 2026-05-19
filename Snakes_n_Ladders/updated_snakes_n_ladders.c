#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RED "\033[1;31m"
#define BLUE "\033[1;34m"
#define YELLOW "\033[1;33m"
#define ORANGE "\033[38;5;208m"
#define GREEN "\033[1;32m"
#define PURPLE "\033[1;35m"
#define RESET "\033[0m"

/* --- Helper Functions --- */

int dice_roll(void) {
	return (rand() % 6 + 1);
}

char *currentplayer(int player) {
	static char *names[5];
	names[0] = "Error";
	names[1] = "Player One";
	names[2] = "Player Two";
	names[3] = "Player Three";
	names[4] = "Player Four";
	if (player < 0 || player > 4)
		return ("Unknown Player");
	return (names[player]);
}

char *playercolor(int p) {
	static char *pcol[5];
	pcol[0] = RESET;
	pcol[1] = BLUE;
	pcol[2] = ORANGE;
	pcol[3] = YELLOW;
	pcol[4] = PURPLE;
	return (pcol[p]);
}

int *make_board(void) {
	int i;
	int *board;
	board = malloc(sizeof(int) * 101);
	if (board == NULL) {
		write(2, "Board memory allocation failed\n", 31);
		return (NULL);
	}
	for (i = 0; i <= 100; i++)
		board[i] = i;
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
	board[99] = -185;
	return (board);
}

/* --- Core Display Logic --- */

void board_to_screen(int *board, int *players, int maxplayers) {
	int i, j, k, index, row, jump, present, startpoint;

	for (i = 100, row = 0; row < 10 && i > 0;) {
		// 71 dashes perfectly match the 71-character row width
		printf("---------------------------------------------------------------"
			   "--------\n");
		for (j = 0; i > 0 && j < 10; j++) {
			present = 0;
			index = (row % 2 == 0) ? (i - j) : (i + j);
			for (k = 1; k <= maxplayers; k++)
				if (players[k] == index)
					present++;

			printf("|");

			if (present == 0) {
				if (board[index] < 0) {
					jump = (abs(board[index]) - 100) - index;
					printf(RED " %4d " RESET, jump);
				} else if (board[index] > 100) {
					jump = (board[index] - 100) - index;
					printf(GREEN "  +%2d  " RESET, jump);
				} else
					printf("  %2d  ", board[index]);
			} else if (present == 1) {
				for (k = 1; k <= maxplayers; k++)
					if (players[k] == index)
						printf("  %sP%d%s  ", playercolor(k), k,
							   playercolor(0));
			} else if (present == 2) {
				printf(" ");
				for (k = 1; k <= maxplayers; k++)
					if (players[k] == index)
						printf("%sP%d%s", playercolor(k), k, playercolor(0));
				printf(" ");
			} else {
				// Ensure 3 or 4 players still occupy 6 visible spaces
				printf(" ");
				for (k = 1; k <= maxplayers; k++)
					if (players[k] == index)
						printf("%s%d%s", playercolor(k), k, playercolor(0));

				for (int p = 0; p < (4 - present); p++)
					printf(" ");
				printf(" ");
			}
		}
		printf("|\n");

		if (row % 2 == 0)
			i -= 19;
		else
			i -= 1;
		row++;
	}
	printf("-------------------------------------------------------------------"
		   "----\n");

	startpoint = 0;
	for (k = 1; k <= maxplayers; k++) {
		if (players[k] == 0) {
			if (!startpoint) {
				printf("Players in starting area: ");
				startpoint = 1;
			}
			printf("%sP%d %s", playercolor(k), k, playercolor(0));
		}
	}
	printf("\n");
}

/* --- Gameplay Logic --- */

int win(int *board, int *players, int maxplayers, int nowplayer) {
	printf("\033[H\033[J");
	printf("\n          Welcome to Snakes and Ladders\n\n\n");
	board_to_screen(board, players, maxplayers);
	printf("\n" YELLOW "************************************" RESET);
	printf("\n %s%s%s wins!! Congratulations!", playercolor(nowplayer),
		   currentplayer(nowplayer), playercolor(0));
	printf("\n" YELLOW "************************************" RESET);
	return (1);
}

void gameplay(int *board, int *players, int maxplayers) {
	int dice, winner = 0, pos, nowplayer = 1;

	while (!winner) {
		printf("\033[H\033[J");
		printf("\n          Welcome to Snakes and Ladders\n\n\n");
		board_to_screen(board, players, maxplayers);
		printf("\n\nPress ENTER to roll the dice for %s%s%s\n",
			   playercolor(nowplayer), currentplayer(nowplayer),
			   playercolor(0));
		while (getchar() != '\n')
			;
		dice = dice_roll();
		printf("%s%s%s rolled a %d\n", playercolor(nowplayer),
			   currentplayer(nowplayer), playercolor(0), dice);

		players[nowplayer] += dice;
		if (players[nowplayer] > 100)
			players[nowplayer] = 100;
		pos = board[players[nowplayer]];

		if (pos < 0) {
			printf("\nOh No! %s%s%s lands on a snake. Go back" RED " %d " RESET
				   "spaces!\n",
				   playercolor(nowplayer), currentplayer(nowplayer),
				   playercolor(0),
				   (abs(pos) - 100 - (players[nowplayer] - dice)));
			players[nowplayer] = abs(pos) - 100;
		} else if (pos > 100) {
			printf("\nNice! %s%s%s climbs a ladder. Advance" GREEN " %d " RESET
				   "spaces!\n",
				   playercolor(nowplayer), currentplayer(nowplayer),
				   playercolor(0), (pos - 100 - players[nowplayer]));
			players[nowplayer] = pos - 100;
		}

		if (players[nowplayer] >= 100)
			winner = win(board, players, maxplayers, nowplayer);
		else {
			nowplayer = (nowplayer >= maxplayers) ? 1 : nowplayer + 1;
			printf("Press ENTER to continue");
			while (getchar() != '\n')
				;
		}
	}
}

int handle_input(void) {
	int numplayers;
	printf("\033[H\033[J\nHow many players (2-4): ");
	while (scanf("%d", &numplayers) != 1 || numplayers < 2 || numplayers > 4) {
		printf("Invalid input. Try again...\n");
		while (getchar() != '\n')
			;
	}
	while (getchar() != '\n')
		;
	printf("OK! Generating game with %d players...\nPress ENTER to start!\n",
		   numplayers);
	while (getchar() != '\n')
		;
	return (numplayers);
}

int main(void) {
	int *board, *players, maxplayers, i;
	srand(time(0));
	if ((board = make_board()) == NULL)
		return (1);
	maxplayers = handle_input();
	players = malloc(sizeof(int) * (maxplayers + 1));
	if (players == NULL) {
		free(board);
		return (1);
	}
	for (i = 0; i <= maxplayers; i++)
		players[i] = 0;
	gameplay(board, players, maxplayers);
	free(players);
	free(board);
	return (0);
}