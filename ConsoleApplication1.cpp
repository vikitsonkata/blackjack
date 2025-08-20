#include <iostream>
#include "Table.h"

int main()
{
	std::cout << "Welcome to BlackJack!\n";
	Table BlackJack;

	// Add players
	BlackJack.addPlayer(Player("Alice"));
	BlackJack.addPlayer(Player("Bob"));
	BlackJack.addPlayer(Player("Criss"));

	// Play the game
	BlackJack.playGame();

	// Print the winner
	BlackJack.printWinner();
	std::cout << "Thanks for playing!\n";

	return 0;
}