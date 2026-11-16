//============================================================================
// Name        : deck.cpp
// Author      : Jason Mai
// Version     : 1.0.0
// Copyright   :
// Description : Implementation for deck class
//============================================================================

#include <iostream>
#include <vector>
#include <random>
#include "Headers/card.h"
#include "Headers/deck.h"
using namespace std;

deck::deck() {
	numCards = 0;
	head = new Node;
	Node* tempptr = head;
	for(int i = 0; i < 4; i++) {
		for(int j = 1; j < 14; j++) {
			tempptr->Card = card(j,i);
			numCards++;

			if(numCards < 52){
				tempptr->next = new Node;
				tempptr = tempptr->next;
			}
			else tempptr->next = nullptr;
		}
	}
}

deck::deck(const deck& copier){
	numCards = 0;
	head = nullptr;
	if(copier.isEmpty()) return;

	//clear old deck
	for(Node* i = head; i != nullptr; i = i->next)
	{
		Node* tempptr = i;
		i = i->next;
		delete tempptr;
	}

	head = new Node;
	head->Card = copier.head->Card;
	numCards++;

	Node* newNode = head;
	for(Node* oldNode = copier.head->next; oldNode != nullptr; oldNode = oldNode->next)
	{
		newNode->next = new Node;
		newNode = newNode->next;
		newNode->Card = oldNode->Card;
		numCards++;
	}
	newNode->next = nullptr;
	newNode = newNode->next;
}

deck::~deck() {
    while (head != nullptr) {
        Node* tempptr = head;
        head = head->next;
        delete tempptr;
    }
}

void deck::shuffle(){
	vector<card> toShuffle;
	for(Node* tempptr = head; tempptr != nullptr; tempptr = tempptr->next){
		toShuffle.push_back(tempptr->Card);
	}

	//get seed, create rng, and define range
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dist(0,numCards - 1);

	std::shuffle(toShuffle.begin(),toShuffle.end(),gen);

	int i = 0;
	for(Node* tempptr = head; tempptr != nullptr; tempptr = tempptr->next){
		tempptr->Card = toShuffle[i++];
	}
}

deck& deck::operator=(const deck& copier){
	if(this == &copier){
		return *this;
	}

	deck* temp = new deck(copier);
	head = temp->head;
	temp->head = nullptr;
	return *this;
}

Node* deck::getCards() const {return head;}

int deck::getNumCards() const {return numCards;}

card deck::drawCard(int num){
	if(isEmpty()){
		std::cout << "Deck is empty! Cannot draw!" << endl;
		return card(0,0);
	}

	Node* parent = nullptr;
	Node* tempptr = head;
	for(int i = 0; i < num; i++){
		parent = tempptr;
		tempptr = tempptr->next;
	}

	card drawn = tempptr->Card;
	if(parent != nullptr)
		parent->next = tempptr->next;
	return drawn;
}

card deck::drawTopCard() {
	card topCard = drawCard(0);
	return topCard;
}

bool deck::addCard(card c) {
	if(numCards >= 52){
		cout << "Error. Cannot add card to deck. Too many cards!" << endl;
		return false;
	}

	Node* tempptr = new Node;
	tempptr->Card = c;
	numCards++;
	tempptr->next = head;
	head = tempptr;
	return true;
}

void deck::printDeck(ostream& outs) const {
	int j = 1;
	for(Node* i = head; i != nullptr; i = i->next){
		outs << "\nCard #" << j << ": " << i->Card << endl;
		j++;
	}
}

bool deck::isEmpty() const {
	return (numCards <= 0 || head == nullptr);
}