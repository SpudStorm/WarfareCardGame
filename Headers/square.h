#pragma once
#include "card.h"
#include <vector>
using namespace std;

class player;
class dealer;

class square {
public:
    square(); //default constructor
    ~square(); //destructor
    int getCardsBuilt();
    //return number of cards built on square
    int setCardsBuilt(int setter);
    //sets number of cards built on square
    bool build(card* toBuild, int count = 1);
    //build one or more cards onto square
    //WARNING: card values lost in building
    //return true if successful, false if not
    void battle(int declaringPlayer, card declare);
    //declares a battle
    //query opponents to contest the battle
    //if contest, go to fight(); if not, go to victory();
    void setPlayers(player* playerList, int count);
    void setDealer(dealer* game);
private:
    int built;
    card winningCard;
    //keep track of winning card as a member var
    vector<card> builtCards;
    //stores cards kept on the square
    player* players;
    //pointer to array of players
    int numPlayers;
    //stores number of players in the game
    vector<card> battlecards;
    //stores cards played on square
    vector<int> battlePlayers;
    //stores 
    int warCardCount;
    dealer* gameDealer;

    int findPlayerIndex(int playerID) const;
    //finds index of a specific player using their ID
    //returns -1 if cannot be found
    void fight();
    //if cards equal, go to war; else, go to victory();
    void war();
    //initiate war mechanic
    void victory(int winner);
    //give all built cards and used cards to winner's victory pile
    void cardEffects(card winner, int winnerID);
};