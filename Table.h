#pragma once
#include <iostream>
#include <cstdlib> // for std::atoi
#include <string>
#include <vector>
#include "Card.h"
#include "Player.h"
#include "Deck.h"

constexpr uint8_t NUMBER_OF_ROUNDS = 5;
constexpr uint8_t INITIAL_CARDS = 2;

class Table
{
public:
	Table() : deck() {}
	Deck& getDeck() {
		return deck;
	}
	void addPlayer(const Player& player) {
		players.push_back(player);
	}
	bool dealCards(int numCards, bool ask = false) {
		bool noCardDrawn = true;
		for (auto& player : players) {
			for (int i = 0; i < numCards; ++i) {
				if (player.getScore() > BLACKJACK) {
					continue;
				}
				char sym{'n'};
				if (ask) {
					std::cout << player.getName() << " want a card? y/n\n";
					std::cin >> sym;
				}
				if (!ask || sym == 'y') {
					player.addCard(deck.draw());
					noCardDrawn = false; // At least one card was drawn
				}
				else {
					player.setActive(false); // Player does not want a card
					std::cout << player.getName() << " does not want a card.\n";
					break; // Stop dealing cards to this player
				}
			}
		}
		return !noCardDrawn; 
	}
	void printTable() {
		std::cout << "Table:\n";
		for (auto& player : players) {
			player.printHand();
			if (player.getFinalScore() < 0) {
				std::cout << "-> Score: BUST\n";
				player.setActive(false);
			}
			else {
				std::cout << "-> Score: " << player.getScore()
					<< " (Max Bonus: " << player.getMaxBonus() << ")\n";
			}
		}
	}
	void clearTable() {
		for (auto& player : players) {
			player.clearHand();
		}
		winner = Player();
	}
	bool playRound(int numCards) {
		if (!dealCards(numCards, true)) {
			std::cout << "No cards were drawn this round.\n";
			return false;
		}
		printTable();
		return true;
	}
	void playGame() {
		dealCards(INITIAL_CARDS);
		printTable();
		for (int i = 0; i < NUMBER_OF_ROUNDS; ++i) {
			std::cout << "Round " << (i + 1) << ":\n";
			if (!playRound(1)) {
				//std::cout << "Ending game due to no cards drawn.\n";
				return;
			}
		}
		clearTable();
	}
    void printWinner() {
		if (players.empty()) {
			std::cout << "No players in the game.\n";
			return;
		}

		winner = players[0];
		for (const auto& player : players) {
			if (player > winner) {
				winner = player;
			}
		}
		std::cout << "Winner: " << winner.getName() 
			<< " with score: " << winner.getFinalScore() << "\n";
    }

	void reInit() {
		clearPlayerHands();
		winner = Player();
		deck = Deck(); // Reinitialize the deck
	}
	void reset() {
		players.clear();
		reInit();
	}
	void shuffleDeck() {
		deck.shuffle();
	}

private:
	Player winner;
	std::vector<Player> players;
	Deck deck; // The deck of cards used in the game


	void addCardToPlayer(const Card& card, Player& player) {
		player.addCard(card);
	}
	void clearPlayerHands() {
		for (auto& player : players) {
			player.clearHand();
		}
	}
	void printPlayerHands() const {
		for (const auto& player : players) {
			player.printHand();
		}
	}
	void calculateScores() {
		for (auto& player : players) {
			player.setScore(player.getFinalScore());
		}
	}
	void sortPlayersByScore() {
		std::sort(players.begin(), players.end(), [](const Player& a, const Player& b) {
			return a.getFinalScore() > b.getFinalScore();
			});
	}
};