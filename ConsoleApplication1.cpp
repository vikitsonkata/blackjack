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

	while(true) {
		// Reset the game state
		BlackJack.reInit();
		std::cout << "Do you want to add some special cards? (y/n): ";
		char choice;
		std::cin >> choice;
		if (choice == 'y') {
			int numCards;
			std::cout << "How many cards do you want to add? ";
			std::cin >> numCards;
			if (numCards <= 0) {
				std::cout << "Invalid number of cards. Please enter a positive number.\n";
				continue; // Ask again for a valid number
			}
			for (int i = 0; i < numCards; ++i) {
				std::cout << "Adding card " << (i + 1) << " to the deck.\n";
				std::cout << "Enter card value (integer): ";
				int value;
				std::cin >> value;
				Card newCard(Card::Rank::Special, Card::Suit::Special, value);
				BlackJack.getDeck().addCard(newCard);
			}
		}

		BlackJack.shuffleDeck();
		BlackJack.playGame();	
		BlackJack.printWinner();
		std::cout << "Game over. Do you want to play again? (Y/n): ";
		std::cin >> choice;
		if (choice == 'n') {
			break; // Exit the loop if the user does not want to play
		}
		std::cout << "\n---------------------------------------------\n";
		std::cout << "\t\tNewGame\n";
	}

	std::cout << "Thanks for playing!\n";

	return 0;
}