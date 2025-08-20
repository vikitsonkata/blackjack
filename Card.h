#pragma once
#include <iostream>
#include <cstdlib> // for std::atoi

class Card
{
public:
	Card(int rank, int suit, int value = 0) : rank(rank), suit(suit) {
		if (value) {
			this->value = value;
		}
		else {
			this->value = rank; // Default value is the rank
		}
	}

	int getRank() const { return rank; }
	int getSuit() const { return suit; }
	int getValue() const { return value; }


private:
	int rank; // 1-13 for Ace to King
	int suit; // 0-3 for Hearts, Diamonds, Clubs, Spades
	int value; // Value of the card, if needed

public:
	bool operator<(const Card& other) const {
		if (rank != other.rank) {
			return rank < other.rank;
		}
		return suit < other.suit;
	}
	bool operator==(const Card& other) const {
		return rank == other.rank && suit == other.suit;
	}
	bool operator!=(const Card& other) const {
		return !(*this == other);
	}
	bool operator>(const Card& other) const {
		return other < *this;
	}
	bool operator<=(const Card& other) const {
		return !(*this > other);
	}
	bool operator>=(const Card& other) const {
		return !(*this < other);
	}
	bool operator<(const int& value) const {
		return rank < value;
	}
	bool operator>(const int& value) const {
		return rank > value;
	}
	bool operator<=(const int& value) const {
		return rank <= value;
	}
	bool operator>=(const int& value) const {
		return rank >= value;
	}
	bool operator==(const int& value) const {
		return rank == value;
	}
	bool operator!=(const int& value) const {
		return rank != value;
	}
	bool operator<(const char* value) const {
		return rank < std::atoi(value);
	}
	bool operator>(const char* value) const {
		return rank > std::atoi(value);
	}
	bool operator<=(const char* value) const {
		return rank <= std::atoi(value);
	}
	bool operator>=(const char* value) const {
		return rank >= std::atoi(value);
	}
	bool operator==(const char* value) const {
		return rank == std::atoi(value);
	}
	bool operator!=(const char* value) const {
		return rank != std::atoi(value);
	}
	friend std::ostream& operator<<(std::ostream& os, const Card& card) {
		const char* suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
		const char* ranks[] = { "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King" };
		os << ranks[card.rank - 1] << " of " << suits[card.suit];
		return os;
	}
};