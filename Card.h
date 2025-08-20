#pragma once  
#include <iostream>  
#include <string>  
#include <cstdlib> // for std::atoi  

class Card  
{  
public:
	enum class Suit {  
		Hearts = 0,  
		Diamonds,  
		Clubs,  
		Spades,
		Special // Special suit, if needed
	};  
	enum class Rank {	  
		Ace = 1,  
		Two,  
		Three,  
		Four,  
		Five,  
		Six,  
		Seven,  
		Eight,  
		Nine,  
		Ten,  
		Jack,  
		Queen,  
		King,  
		Special // Special card, if needed  
	};
private:
	Rank rank; // 1-13 for Ace to King  
	Suit suit; // 0-3 for Hearts, Diamonds, Clubs, Spades  
	int value; // Value of the card, if needed  

public:
	Card(int rank, int suit, int value = 0)
		: rank(static_cast<Rank>(rank)), suit(static_cast<Suit>(suit)) {
		if (value) {
			this->value = value;
		}
		else {
			this->value = rank; // Default value is the rank  
		}
	}
	Card(Rank rank, Suit suit, int value = 0)
		: rank(rank), suit(suit) {
		if (value) {
			this->value = value;
		}
		else {
			this->value = static_cast<int>(rank);
		}
	}

	Rank getRankEnum() const { return rank; }  
	Suit getSuitEnum() const { return suit; }  

	std::string getSuitStr() const {  
		const char* suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };  
		return suits[static_cast<int>(suit)];  
	}  
	std::string getRankStr() const {  
		const char* ranks[] = { "Ace", "Two", "Three", "Four", "Five",  
			"Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King" };  
		return ranks[static_cast<int>(rank) - 1]; // Adjust for 0-based index  
	}  
	int getValue() const { return value; }  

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
		return static_cast<int>(rank) < value;  
	}  
	bool operator>(const int& value) const {  
		return static_cast<int>(rank) > value;  
	}  
	bool operator<=(const int& value) const {  
		return static_cast<int>(rank) <= value;  
	}  
	bool operator>=(const int& value) const {  
		return static_cast<int>(rank) >= value;  
	}  
	bool operator==(const int& value) const {  
		return static_cast<int>(rank) == value;  
	}  
	bool operator!=(const int& value) const {  
		return static_cast<int>(rank) != value;  
	}  
	bool operator<(const char* value) const {  
		return static_cast<int>(rank) < std::atoi(value);  
	}  
	bool operator>(const char* value) const {  
		return static_cast<int>(rank) > std::atoi(value);  
	}  
	bool operator<=(const char* value) const {  
		return static_cast<int>(rank) <= std::atoi(value);  
	}  
	bool operator>=(const char* value) const {  
		return static_cast<int>(rank) >= std::atoi(value);  
	}  
	bool operator==(const char* value) const {  
		return static_cast<int>(rank) == std::atoi(value);  
	}  
	bool operator!=(const char* value) const {  
		return static_cast<int>(rank) != std::atoi(value);  
	}  
	friend std::ostream& operator<<(std::ostream& os, const Card& card) {  
		if (card.getRankEnum() == Card::Rank::Special || 
			card.getSuitEnum() == Card::Suit::Special) {
				// Handle special cards differently
			os << "Special Card with value: " << card.getValue();
			return os;
		}
		os << card.getRankStr() << " of " << card.getSuitStr();  
		return os;  
	}  
};