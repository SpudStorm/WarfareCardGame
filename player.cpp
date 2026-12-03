//============================================================================
// Name        : player.cpp
// Author      : Jason Mai
// Version     : 2.0.0
// Copyright   :
// Description : Implementation for player class
//============================================================================

#include <iostream>
#include "Headers/deck.h"
#include "Headers/square.h"
#include "Headers/map.h"
#include "Headers/player.h"
using namespace std;

player::player(int pid) : id(pid), army(nullptr), hand(nullptr),
    turnOrder(0), victoryPile(0) {}

player::player() : player(0) {}

player::~player() {
    delete hand;
    delete army;
    hand = nullptr;
    army = nullptr;
}

deck* player::getHand() const {
    return hand;
}

deck* player::getArmy() const {
    return army;
}

deck* player::setHand(deck* toSet){
    deck* old = hand;
    hand = toSet;
    return old;
}

deck* player::setArmy(deck* toSet){
    deck* old = army;
    army = toSet;
    return old;
}

bool swapHands(player& swap1, player& swap2){
    deck* hand1 = swap1.hand;
    deck* hand2 = swap2.hand;
    if(hand1 == nullptr || hand2 == nullptr)
        return false;
    
    deck* temp;
    temp = swap1.hand;
    swap1.hand = swap2.hand;
    swap2.hand = temp;
    return true;
}

bool swapArmies(player& swap1, player& swap2){
    deck* army1 = swap1.army;
    deck* army2 = swap2.army;
    if(army1 == nullptr || army2 == nullptr)
        return false;
    
    deck* temp;
    temp = swap1.army;
    swap1.army = swap2.army;
    swap2.army = temp;
    return true;
}

player& player::operator=(const player& copier){
    if(this == &copier) return *this;

    delete hand;
    delete army;

    id = copier.id;
    hand = (copier.hand != nullptr) ? new deck(*copier.hand) : nullptr;
    army = (copier.army != nullptr) ? new deck(*copier.army) : nullptr;
    turnOrder = copier.turnOrder;
    victoryPile = copier.victoryPile;
    return *this;
}

int player::getTurnOrder() const {
    return turnOrder;
}
void player::setTurnOrder(int num){
    turnOrder = num;
}
int player::getVictory() const{
    return victoryPile;
}
int player::winCards(int won){
    victoryPile += won;
    return won;
}

bool player::build(map& gameMap, int sector, card* toPlay){
    if(sector < 0 || sector > 8)
        return false;
    if(toPlay == nullptr) return false;

    square* s = gameMap.getSector(sector);
    s->build(toPlay);
    return true;
}

bool player::battle(map& gameMap, int sector, const card& toDeclare){
    if(sector < 0 || sector > 8)
        return false;

    square* s = gameMap.getSector(sector);
    s->battle(id, toDeclare);
    return true;
}

bool player::pass() {return true;}