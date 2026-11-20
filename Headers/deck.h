//============================================================================
// Name        : deck.h
// Author      : Jason Mai
// Version     : 2.0.0
// Copyright   :
// Description : Interface for deck class
//============================================================================

#pragma once
#include <iostream>
#include <vector>
#include "card.h"
using namespace std;

enum deckTypes{
	Army, //0
	Hand //1
};

class deck{
public:
	deck(deckTypes t);
	//initialize a full deck of t
	deck();
	//default constructor, initialize a full deck of type army
	deck(const deck& copier);
	//copy constructor
	~deck();
	//destructor
	void shuffle();
	//shuffles deck
	deck& operator =(const deck& copier);
	//assignment operator
	vector<card>* getCards() const;
	//returns pointer to card vector
	int getNumCards() const;
	//returns number of cards in array
	card drawCard(int num);
	//returns card in num position in array (0 to numCards-1) 
	//and then erases it
	//returns invalid card(0,0) if deck is empty
	card drawTopCard();
	//uses drawCard for the top card in the vector
	void addCard(card c,bool addToFront = false);
	//add card to deck, add to front if bool is true, false if not
	//default false, WARNING: addToFront = true is O(n) (inefficient)
	void addCard(int rank, int suit, bool addToFront = false);
	//add card by values
	void merge(deck& d);
	//merge two decks and delete the other deck d
	void printDeck(ostream& outs = cout) const;
	//prints the whole deck using card insertion operator
	bool isEmpty() const; 
	//returns true if deck is empty
	deckTypes getType() const;
	//return the type of 
	void switchTypes();
	//switch deckType from army to hand or vice versa
private:
	vector<card> cards;
	deckTypes type;
};