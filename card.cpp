//============================================================================
// Name        : card.cpp
// Author      : Jason Mai
// Version     : 1.0.0
// Copyright   :
// Description : Implementation for card class
//============================================================================

#include <iostream>
#include <string>
#include <cctype>
#include "Headers/card.h"
using namespace std;

card::card(int rankVal, int suitVal) : rank(rankVal), suit(suitVal) {
	//empty
}

card::card() : card(1,3) { //Ace of Spades
	//empty
}

card::~card() = default;

ostream& operator <<(ostream& outs, card insertCard) {
	insertCard.printRankName(outs);
	outs << " of ";
	insertCard.printSuitName(outs);
	return outs;
}

istream& operator >>(istream& ins, card& added) {
	string input;
	if (!getline(ins, input)) //get input
		return ins;

	//split the string
	size_t pos = input.find(" of ");
	if(pos == string::npos)
		return ins;
	string rankName = input.substr(0,pos);
	string suitName = input.substr(pos + 4);

	//turn to lowercase
	for (char &c : rankName) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
	for (char &c : suitName) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }

	//parse input string
	if(rankName == "ace")
		added.rank = 1;
	else if (rankName == "jack")
		added.rank = 11;
	else if (rankName == "queen")
		added.rank = 12;
	else if (rankName == "king")
		added.rank = 13;
	else{
		try{
			added.rank = std::stoi(rankName); //convert string to integer
			if(added.rank < 1 || added.rank > 13)
				throw added.rank;
		}
		catch(...){
			cout << "Error. Card rank is invalid." << endl;
			return ins;
		}
	}

	if(suitName == "diamonds")
		added.suit = 0;
	else if (suitName == "clubs")
		added.suit = 1;
	else if (suitName == "hearts")
		added.suit = 2;
	else if (suitName == "spades")
		added.suit = 3;
	else{
		cout << "Error. Invalid suit. Defaulting to Spades." << endl;
		added.suit = 3;
	}

	return ins;
}

bool operator <(const card& card1, const card& card2) {
	//only copy the rank int value
	int rank1 = card1.rank, rank2 = card2.rank;
	#ifdef ACE_HIGH
	//ace high logic
	//turn ace into 14, higher than king
		if(rank1 == 1) rank1 = 14;
		if(rank2 == 1) rank2 = 14;
	#endif
	//regular comparison logic
	if(rank1 < rank2)
		return true;
	else if(rank1 > rank2)
		return false;
	else 
		return (card1.suit < card2.suit);
}

bool operator >(const card& card1, const card& card2) {
	int rank1 = card1.rank, rank2 = card2.rank;
	#ifdef ACE_HIGH
	//ace high logic
	//turn ace into 14, higher than king
		if(rank1 == 1) rank1 = 14;
		if(rank2 == 1) rank2 = 14;
	#endif
	//regular comparison logic
	if(rank1 > rank2)
		return true;
	else if(rank1 < rank2)
		return false;
	else 
		return (card1.suit > card2.suit);
}

bool operator ==(const card& card1, const card& card2) {
	return ((card1.rank == card2.rank) && (card1.suit == card2.suit));
}

card& card::operator =(const card& copier) {
	rank = copier.rank;
	suit = copier.suit;
	return *this;
}

void card::printRankName(ostream& outs) const {
	if(rank == 1){
		outs << "Ace";
		return;
	}

	if(isFaceCard() == false)
		outs << rank;
	else{
		switch(rank){
			case 11:
				outs << "Jack";
				return;
			case 12:
				outs << "Queen";
				return;
			case 13:
				outs << "King";
				return;
		}
	}
}

void card::printSuitName(ostream& outs) const {
	switch(suit){
		case 0:
			outs << "Diamonds";
			return;
		case 1:
			outs << "Clubs";
			return;
		case 2:
			outs << "Hearts";
			return;
		case 3:
			outs << "Spades";
			return;
	}
}

bool card::isFaceCard() const {
	return (rank >= 11); //Jack or higher
}

bool card::isValid() const {
	if(rank >= 1 && rank <= 13){ //Standard deck ranks
		if(suit >= 0 && suit <= 3) // 4 suits
			return true;
	}
	std::cout << "Error. Card invalid." << endl;
	return false;
}