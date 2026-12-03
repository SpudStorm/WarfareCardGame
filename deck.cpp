//============================================================================
// Name        : deck.cpp
// Author      : Jason Mai
// Version     : 2.2.0
// Copyright   :
// Description : Implementation for deck class
//============================================================================

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include "Headers/card.h"
#include "Headers/deck.h"
using namespace std;

deck::deck(deckTypes t) : type(t){
	if(t == Hand) return;
	
	for(int i = 0; i < 4; i++) {
		for(int j = 1; j < 14; j++) {
			cards.push_back(card(j,i));
		}
	}
}

deck::deck() : deck(Army) {}

deck::deck(const deck& copier){
	if(copier.isEmpty()) return;

	//clear old deck
	cards.clear();

	for(int i = 0; i < copier.getNumCards(); i++)
	{
		cards.push_back(copier.cards[i]);
	}
	type = copier.type;
}

deck::~deck() = default;

void deck::shuffle(){
	//get seed, create rng, and define range
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dist(0,getNumCards() - 1);

	std::shuffle(cards.begin(),cards.end(),gen);
}

deck& deck::operator=(const deck& copier){
	if(this == &copier){
		return *this;
	}

	deck* temp = new deck(copier);
	cards = temp->cards;
	temp = nullptr;
	return *this;
}

vector<card>* deck::getCards() const {
    return const_cast<vector<card>*>(&cards);
}

int deck::getNumCards() const {return cards.size();}

card deck::drawCard(int num){
	if(isEmpty()){
		std::cout << "Deck is empty! Cannot draw!" << endl;
		return card(0,0);
	}

	card drawn = cards[num];
	cards.erase(cards.begin() + num);
	return drawn;
}

card deck::drawTopCard() {
	return drawCard(0);
}

void deck::addCard(card c, bool addToFront) {
	if(!c.isValid()){
		cout << "Error. Invalid Card!" << endl;
		return;
	}
	
	if(!addToFront){
		cards.push_back(c);
		return;
	}
	else{
		vector<card> temp = {c};
		for(int i = 0; i < getNumCards(); i++)
			{
				temp.push_back(cards[i]);
			}
		cards = temp;
	}
}

void deck::addCard(int rank, int suit, bool addToFront) {
	card c(rank,suit);
	addCard(c, addToFront);
}

void deck::merge(deck& d){
	cards.insert(cards.end(),d.cards.begin(),d.cards.end());
	delete &d;
}

void deck::printDeck(ostream& outs) const {
	outs << "\nCards, from bottom to top: ";
	int j = 1;
	for(int i = 0; i < getNumCards(); i++){
		outs << cards[i] << endl;
		j++;
	}
}

bool deck::isEmpty() const {
	return (cards.size() <= 0);
}

deckTypes deck::getType() const {
	return type;
}

void deck::switchTypes(){
	if(type == Army)
		type = Hand;
	else type = Army;
}