#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int	strlength(char *word)
{
	int len;

	len = 0;
	while (*word)
	{
		len++;
		word++;
	}
	return (len);
}

int	only_alpha_hyphen(char *word)
{
	while (*word)
	{
		if (!((*word >= 'a' && *word <= 'z') || (*word >= 'A' && *word <= 'Z') || (*word == '-')))
			return (0);
		word++;
	}
	return (1);
}

char *str_malloc(int wordlen, char *ans, int n)
{
	char	*str;
	int		i;

	i = 0;
	str = malloc(sizeof(char) * (wordlen + 1));
	if (!str)
		return (NULL);
	if (n == 1)
	{
		for (i = 0; i < wordlen; i++)
			str[i] = '_';
	}
	else if (ans != NULL)
	{
		for (i = 0; i < wordlen; i++)
		{
			if (ans[i] >= 'a' && ans[i] <= 'z')
				str[i] = (ans[i] - 32);
			else
				str[i] = ans[i];
		}
	}
	str[wordlen] = '\0';
	return (str);
}

void	print_game(char *word, char *guess, int wordlen, int turns, int n)
{
	int i;
	i = 0;
	printf("\033[H\033[J");
	printf("Welcome to Hangman\n\n");
	for (i = 0; i < wordlen; i++)
	{
		write(1, &guess[i], 1);
		write(1, " ", 1);
	}
	write(1, "\n\n\n", 3);
	if (n == 0)
		printf("Your target word has %d letters.\nYou have %d turns left.\nEnter your first guess: ", wordlen, turns);
	else if (n == 1)
	{
		if (turns > 1)
			printf("You have %d turns left.\nEnter your next guess : ", turns);
		else if (turns == 1)
			printf("You have 1 turn left!\nEnter your final guess : ");
	}
	else if (n == 2)
		printf("Congratulations! You win!");
	else if (n == 3)
				printf("Game Over! The target word was %s", word);
}




void	gameplay(char *word, char *guess, int wordlen)
{
	int		turns;
	char	input;
	int		found;
	int		i;
	int		first;

	turns = 10;
	first = 1;
	while (turns > 0)
	{
		found = 0;
		if (first == 1)
		{
			print_game(word, guess, wordlen, turns, 0);
			first = 0;
		}
		else
			print_game(word, guess, wordlen, turns, 1);
		if (scanf(" %c", &input) == 1)
		{
			while (getchar() != '\n');
			if (!((input >= 'a' && input <= 'z') || (input >= 'A' && input <= 'Z') || (input == '-')))
			{
				printf("Invalid character! Please use letters or hyphens.\n");
			}
			else
			{
				if (input >= 'a' && input <= 'z')
					input -= 32;
				for (i = 0; word[i] != '\0'; i++)
				{
					if (word[i] == input)
					{
						guess[i] = input;
						found = 1;
					}
				}
				if (!found)
				{
					printf("Incorrect guess. Try again.\n");
					turns--;
					getchar();
				}
				else if (strcmp(word, guess) == 0)
				{
					print_game(word, guess, wordlen, turns, 2);
					return;
				}
				else if (found == 1 && strcmp(word, guess) != 0)
				{
					printf("Nice! You guessed %c correctly!", input);
					getchar();
				}
			}
		}
	}
	if (turns == 0)
		print_game(word, guess, wordlen, turns, 3);
}


int	main(int argc, char **argv)
{
	int	wordlen;
	char *guess;
	char *answer;

	if (argc != 2)
	{
		write(2, "Exactly one word must be input. Run the program again.\n", 55);
		return (1);
	}
	wordlen = strlength(argv[1]);
	if (!only_alpha_hyphen(argv[1]))
	{
		write(2, "Invalid input. Only letters and \"-\" can be input\n", 49);
		return (1);
	}
	if (wordlen < 2)
	{
		write(2, "Word length insufficient.\n", 26);
		return (1);
	}
	guess = str_malloc(wordlen, NULL, 1);
	if (!guess)
	{
		write(2, "Board memory allocation failed\n", 31);
		return (1);
	}
	answer = str_malloc(wordlen, argv[1], 0);
	if (!answer)
	{
		write(2, "Board memory allocation failed\n", 31);
		free(guess);
		return (1);
	}
	gameplay(answer, guess, wordlen);
	free(guess);
	free(answer);
	return (0);
}