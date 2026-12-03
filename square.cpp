//============================================================================
// Name        : square.cpp
// Author      : Bill Nguyen
// Version     : 
// Copyright   :
// Description : Implementation for Square class
//============================================================================

#include <iostream>
#include <vector>
#include <limits>
#include <cstdlib>
#include <algorithm>
#include "Headers/dealer.h"
#include "Headers/square.h"

using namespace std;

// Default Constructor
square::square(){
    built = 0;
    winningCard = card();
    players = nullptr;
    numPlayers = 0;
    warCardCount = 0;
    gameDealer = nullptr;
}

// Destructor
square::~square(){
}


//Return number of cards built on square
int square::getCardsBuilt(){
    return built;
}

//Sets number of cards built on square
int square::setCardsBuilt(int setter){
    if (setter < 0 || setter > builtCards.size()){
        return built;
    }
    
    builtCards.resize(setter);
    built = builtCards.size();

    return built;
}

// builds cards onto square
bool square::build(card* toBuild, int count){
    if (toBuild == nullptr || count <= 0) {
        return false;
    }


    for (int i = 0; i < count; i++){
        builtCards.push_back(   toBuild[i]);
        built++;
    }

    return true;
}
//Declares a battle
void square::battle(int declaringPlayer, card declare){
    int playerIndex = findPlayerIndex(declaringPlayer);

    if (playerIndex == -1){
        return;
    }

    battlecards.clear();
    battlePlayers.clear();
    warCardCount = 0;

    battlecards.push_back(declare);
    battlePlayers.push_back(declaringPlayer);

    cout << "\nPlayer " << declaringPlayer << " has declared a battle \n";

    for (int i = 1; i < numPlayers; i++){
        int opponentIndex = (playerIndex + i) % numPlayers;
        int opponentID = opponentIndex + 1;

        deck* opponentHand = players[opponentIndex].getHand();

        if (opponentHand == nullptr || opponentHand->isEmpty()){
            continue;
        }

        char choice;

        while (true) {
            cout << "\nPlayer " << opponentID << ", do you want to contest? (y/n): ";
            
            if (cin >> choice && (choice =='y' || choice == 'Y' || choice == 'n' || choice == 'N')){
                break;
            }

            cout << "Invalid Input, enter y or n \n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (choice == 'n' || choice == 'N'){
            continue;
        }

        cout << "\nPlayer " << opponentID << "'s Hand: \n";

        for (int c = 0; c < opponentHand->getNumCards(); c++){
            cout << "[" << c << "]" << (*opponentHand->getCards())[c] << "\n";
        }

        int cardIndex;

        while (true){
            cout << "Choose a card Index to contest with: ";

            if (cin >> cardIndex && cardIndex >= 0 && cardIndex < opponentHand->getNumCards()){
                break;
            }

            cout << "Invalid Card Index, try again, \n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        card contestCard = opponentHand->drawCard(cardIndex);

        battlecards.push_back(contestCard);
        battlePlayers.push_back(opponentID);
    }


    cout << "BATTLE CARDS: \n";

    for (int i = 0; i < battlecards.size(); i++){
        cout << "Player " << battlePlayers[i] << ": " << battlecards[i] << ". \n";
    }

    fight();
    
}

//Give square access to the player array
void square::setPlayers(player* playerList, int count){
    players = playerList;
    numPlayers = count;
}

//give square access to the dealer
void square::setDealer(dealer* game){
    gameDealer = game;
}

//Find a player index using id
int square::findPlayerIndex(int playerID) const{
    if (players == nullptr || playerID < 1 || playerID > numPlayers){
        return -1;
    }

    return playerID - 1;
}

//compare cards played in battle
void square::fight(){

    if (battlecards.empty()){
        return;
    }

    int winnerIndex = 0;
    vector<int> tiedPlayers;

    tiedPlayers.push_back(0);

    for (int i = 1; i < battlecards.size(); i++){
        int currentRank = battlecards[i].getRank();
        int winningRank = battlecards[winnerIndex].getRank();

        if (currentRank == 1){
            currentRank = 14;
        }

        if (winningRank == 1){
            winningRank = 14;
        }

        if (currentRank > winningRank){
            winnerIndex = i;
            tiedPlayers.clear();
            tiedPlayers.push_back(i);
        }

        else if (currentRank == winningRank){
            tiedPlayers.push_back(i);
        }
    }

    if (tiedPlayers.size() > 1){
            cout << "\n The battle is TIED! WAR! \n";
            war();
            return;
    }    

    winningCard = battlecards[winnerIndex];

    int winner = battlePlayers[winnerIndex];

    cout << "\n Player " << winner << " wins the battle with " << winningCard << "! \n";

    victory(winner);
}

// war mechanic
void square::war(){
    
    vector<int> participants;

    int highestRank = -1;

    for (int i = 0; i < battlecards.size(); i++){
        int rank = battlecards[i].getRank();

        if (rank == 1){
            rank = 14;
        }

        if (rank > highestRank){
            highestRank = rank;
            participants.clear();
            participants.push_back(battlePlayers[i]);
        }

        else if (rank == highestRank){
            participants.push_back(battlePlayers[i]);
        }
    }

    while (participants.size() > 1){
        vector<int> roundPlayers;
        vector<card> roundCards;

        cout << "\n ~~~~~~~~~~~~ WAR ~~~~~~~~~~~~ \n";

        for (int id : participants){
            int index = findPlayerIndex(id);

            if (index == -1){
                continue;
            }

            deck* hand = players[index].getHand();

            if (hand == nullptr || hand->isEmpty()){
                continue;
            }

            //one card for face up
            int faceDownCount = hand->getNumCards() - 1;

            if (faceDownCount > 3){
                faceDownCount = 3;
            }

            for (int i = 0; i < faceDownCount; i++){
                hand->drawTopCard();
                warCardCount++;
            }

            //last card played is face up
            card faceUpCard = hand->drawTopCard();

            battlecards.push_back(faceUpCard);
            battlePlayers.push_back(id);

            roundCards.push_back(faceUpCard);
            roundPlayers.push_back(id);

            cout << "Player " << id << " plays a face-up " << faceUpCard << ". \n";
        }


        if (roundPlayers.empty()){
            cout << "No Players have cards remaining for war. \n";
            return;
        }

        int winnerIndex = 0;
        int roundHighest = roundCards[0].getRank();

        if (roundHighest == 1){
            roundHighest = 14;
        }

        vector<int> tiedPlayers;
        tiedPlayers.push_back(0);

        for (int i = 1; i < roundCards.size(); i++){
            int rank = roundCards[i].getRank();
            if (rank == 1){
                rank = 14;
            }
            
            if (rank > roundHighest){
                roundHighest = rank;
                winnerIndex = i;
                tiedPlayers.clear();
                tiedPlayers.push_back(i);
            }

            else if (rank == roundHighest){
                tiedPlayers.push_back(i);
            }
        }

        if (tiedPlayers.size() == 1){
            int winner = roundPlayers[winnerIndex];
            winningCard = roundCards[winnerIndex];

            cout << "\nPlayer " << winner << " wins War with " << winningCard << ". \n";

            victory(winner);
            return;
        }

        cout << "War is tied again!\n";

        participants.clear();

        for (int index : tiedPlayers){
            participants.push_back(roundPlayers[index]);
        }
    }

    // if only one player is eligible, they win
    if (participants.size() == 1){
        int winner = participants[0];

        cout << "\nPlayer " << winner << " wins because other tied players ran out of cards.";
        
        for (int i = battlePlayers.size() - 1; i >= 0; i--){
            if (battlePlayers[i] == winner){
                winningCard = battlecards[i];
                break;
            }
        }

        victory(winner);
    }
}

void square::cardEffects(card winner, int winnerID){
    int rank = winner.getRank();
    int winnerIndex = findPlayerIndex(winnerID);

    if (winnerIndex == -1){
        return;
    }

    player& winningPlayer = players[winnerIndex];

    vector<int> contestants;
    for (int id: battlePlayers){
        if (id == winnerID){
            continue;
        }
        if (find(contestants.begin(), contestants.end(), id) == contestants.end()){
            contestants.push_back(id);
        }
    }

    // 2 = swap hands and armies with contesting players
    if (rank == 2){
        for (int id : contestants){
            if (id == winnerIndex + 1){
                continue;
            }

            int opponentIndex = findPlayerIndex(id);

            if (opponentIndex != -1){
                swapHands(winningPlayer, players[opponentIndex]);
                swapArmies(winningPlayer, players[opponentIndex]);
            }
        }
    }

    //3 = rotate hands with all players clockwise
    else if (rank == 3){
        for (int i = numPlayers - 1; i >= 1; i--){
            int currentIndex = (winnerIndex + i) % numPlayers;
            int previousIndex = (winnerIndex + i - 1) % numPlayers;

            swapHands(players[currentIndex], players[previousIndex]);
        }
    }

    // 4 = Draw 2 cards from army
    else if (rank == 4){
        deck* army = winningPlayer.getArmy();
        deck* hand = winningPlayer.getHand();

        for (int i = 0; i < 2; i++){
            if (army != nullptr && hand != nullptr && !army->isEmpty()){
                hand->addCard(army->drawTopCard());
            }
        }
    }

    //5-6 = contesting players return one hand card to army
    else if (rank == 5 || rank == 6){
        for (int id : contestants){
            if (id == winnerIndex + 1){
                continue;
            }

            int opponentIndex = findPlayerIndex(id);

            if (opponentIndex == -1){
                continue;
            }

            deck* hand = players[opponentIndex].getHand();
            deck* army = players[opponentIndex].getArmy();

            if (hand != nullptr && army != nullptr && !hand->isEmpty()){
                card returned = hand->drawTopCard();
                army->addCard(returned);
                army->shuffle();
            }
        }
    }

    //7-8 = draw one card from army
    else if (rank == 7 || rank == 8){
        deck* hand = winningPlayer.getHand();
        deck* army = winningPlayer.getArmy();

        if (hand != nullptr && army != nullptr && !army->isEmpty()){
            hand->addCard(army->drawTopCard());
        }
    }

    //9 - 10 = reveal one random card from contesting player's hand
    else if (rank == 9 || rank == 10){
        for (int id : contestants){
            if (id == winnerIndex + 1){
                continue;
            }

            int opponentIndex = findPlayerIndex(id);

            if (opponentIndex == -1){
                continue;
            }

            deck* hand = players[opponentIndex].getHand();

            if (hand != nullptr && !hand->isEmpty()){
                int randomIndex = rand() % hand->getNumCards();

                cout << "Player " << id << "'s revealed card: " << (*hand->getCards())[randomIndex] << "\n";

                break;
            }
        }
    }

    // JACK = reverse turn direction
    else if (rank == 11) {
        if (gameDealer != nullptr){
            gameDealer->reverseDirection();
            cout << "Turn Direction Reversed! \n";
        }
    }

    //ACE: Skip next player's turn
    else if (rank == 1) {
        if (gameDealer != nullptr){
            gameDealer->skipNextTurn();
            cout << "Next Player's turn will be SKIPPED! \n";
        }
    }
}

// Give built cards and battled cards to winner
// ALTHOUGH CONTESTING PLAYER ALSO GETS BOTH
void square::victory(int winner){
    int playerIndex = findPlayerIndex(winner);

    if (playerIndex == -1){
        return;
    }

    int cardsWon = static_cast<int>(builtCards.size());
    cardsWon += static_cast<int>(battlecards.size());
    cardsWon += warCardCount;

    players[playerIndex].winCards(cardsWon);

    cout << "Player " << winner << "collects " << cardsWon << "cards! \n";

    cardEffects(winningCard, winner);

    builtCards.clear();
    built = 0;

    battlecards.clear();
    battlePlayers.clear();
    warCardCount = 0;
}
