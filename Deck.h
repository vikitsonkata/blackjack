#pragma once
#include "Card.h"
#include <algorithm>
#include <random>
#include <iostream>
#include <vector>

constexpr uint8_t FACE_CARD_VALUE = 10;

class Deck {
public:
	Deck() {
		for (int suit = 0; suit < 4; ++suit) {
			for (int rank = 1; rank <= 10; ++rank) {
				cards.emplace_back(rank, suit);
			}
			cards.emplace_back(11, suit, FACE_CARD_VALUE); // Jack
			cards.emplace_back(12, suit, FACE_CARD_VALUE); // Queen
			cards.emplace_back(13, suit, FACE_CARD_VALUE); // King
		}
		shuffle();
	}
	void shuffle() {
		std::random_device rd;
		std::mt19937 g(rd());
		std::shuffle(cards.begin(), cards.end(), g);
	}
	Card draw() {
		if (cards.empty()) {
			throw std::out_of_range("No cards left in the deck");
		}
		Card card = cards.back();
		cards.pop_back();
		return card;
	}
	void printDeck() const {
		for (const auto& card : cards) {
			std::cout << card << std::endl;
		}
	}
	void addCard(const Card& card) {
		cards.push_back(card);
	}
private:
	std::vector<Card> cards;
};
