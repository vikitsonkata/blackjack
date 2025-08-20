#pragma once
#include <iostream>
#include <cstdlib> // for std::atoi
#include <string>
#include <vector>
#include <numeric> // Include this header for std::accumulate
#include "Card.h"

constexpr uint8_t BLACKJACK = 21;
constexpr uint8_t ACE_BONUS = 10;

class Player
{
public:
	Player() : name("Unnamed Player"), score(0) {} // Default constructor added  
	Player(const std::string& name) : name(name), score(0) {}
	void addCard(const Card& card) {
		hand.push_back(card);
		score += card.getValue(); // Assuming score is the sum of card ranks
		if (card.getValue() == 1) { // Assuming Ace is worth 1 point
			bonus.push_back(ACE_BONUS); // Bonus for Ace
		}
	}
	void clearHand() {
		hand.clear();
	}
	void printHand() const {
		std::cout << name << "'s hand:\n";
		for (const auto& card : hand) {
			std::cout << "\t" <<  card << std::endl;
		}
	}
	int getScore() const {
		return score;
	}
	int getMaxBonus() const {
		return std::accumulate(bonus.begin(), bonus.end(), 0);
	}
	int getFinalScore() const {
		if (score > BLACKJACK) {
			return -1; // If score exceeds BLACKJACK, return -1 for bust
		}
		int tempScore = score;
		for (auto& b : bonus) {
			tempScore += b;
			if (tempScore > BLACKJACK) {
				return tempScore - b;
			}
		}
		return tempScore; // Final score includes bonus points
	}

	void setScore(int newScore) {
		score = newScore;
	}
	const std::string& getName() const {
		return name;
	}
	void setActive(bool isActive) {
		active = isActive;
	}
	bool isActive() const {
		return active;
	}
	bool operator<(const Player& other) const {
		return getFinalScore() < other.getFinalScore();
	}
	bool operator>(const Player& other) const {
		return getFinalScore() > other.getFinalScore();
	}
	bool operator==(const Player& other) const {
		return getFinalScore() == other.getFinalScore();
	}

private:
	std::string name;
	int score;
	bool active = true; // Player's active status
	std::vector<int> bonus = {}; // Bonus points, if applicable
	std::vector<Card> hand; // Player's hand of cards
};

