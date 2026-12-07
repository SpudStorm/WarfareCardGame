#include "Headers/dealer.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

dealer::dealer() {
    currentTurn = -1;
    direction = 1;
    players = nullptr;
    numPlayers = 0;
    skipTurn = false;
    srand(static_cast<unsigned int>(time(nullptr)));
}

dealer::~dealer() {
    delete[] players;
    players = nullptr;
}

void dealer::startGame() {
    cout << "=====================================\n";
    cout << "         WELCOME TO WARFARE!         \n";
    cout << "=====================================\n";
    cout << "Press ENTER to start the game...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (true) {
        cout << "Enter number of players (2 - 8): ";
        if (cin >> numPlayers && numPlayers >= 2 && numPlayers <= 8) {
            break;
        }
        cout << "Invalid input. Please enter a number between 2 and 8.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Create dynamic array of players and assigns their IDs
    players = new player[numPlayers];
    for (int i = 0; i < numPlayers; i++) {
        players[i] = player(i+1);
        players[i].setTurnOrder(i + 1);
        players[i].setHand(new deck(Hand)); // Empty hand
    }

    for (int i = 0; i < 9; i++){
        field.getSector(i)->setDealer(this);
        field.getSector(i)->setPlayers(players, numPlayers); //gives squares access to player arrays to grant victory cards
    }

    dealCards();
    passTurn(); // Increments currentTurn from -1 to 0 and calls turn()
}

void dealer::dealCards() {
    // Number of decks = ceil(numPlayers / 2.0)
    int numDecks = (numPlayers + 1) / 2;
    deck masterPool(Army); // Starts with 1 full 52-card deck

    for (int i = 1; i < numDecks; i++) {
        deck extraDeck(Army);
        masterPool.merge(extraDeck);
    }

    // Optional short-game mode
    char shortChoice;
    cout << "Play a shortened game (half cards)? (y/n): ";
    cin >> shortChoice;
    masterPool.shuffle();

    if (shortChoice == 'y' || shortChoice == 'Y') {
        int halfCount = masterPool.getNumCards() / 2;
        for (int i = 0; i < halfCount; i++) {
            masterPool.drawTopCard();
        }
    }

    int totalCards = masterPool.getNumCards();
    int cardsPerPlayer = totalCards / numPlayers;
    int leftoverCards = totalCards % numPlayers;

    // Deal each player's army
    for (int p = 0; p < numPlayers; p++) {
        deck* pArmy = new deck(Hand); // Empty deck container
        pArmy->switchTypes();         // Switch type to Army
        for (int c = 0; c < cardsPerPlayer; c++) {
            pArmy->addCard(masterPool.drawTopCard());
        }
        players[p].setArmy(pArmy);
    }

    // Place leftover cards onto random squares (0 - 8)
    for (int i = 0; i < leftoverCards; i++){
        card leftover = masterPool.drawTopCard();

        int randSector = rand() % 9;
        square* sq = field.getSector(randSector);

        sq->build(&leftover);
    }

    initialBuilding();
}

void dealer::initialBuilding() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int p = 0; p < numPlayers; p++) {
        cout << "\n--- Player " << (p + 1) << " Initial Building (10 cards) ---\n";
        cout << "Enter 'r' to randomize placement, or press ENTER to choose manually: ";
        char choice;
        cin >> choice;

        if (choice == 'r' || choice == 'R') {
            for (int c = 0; c < 10; c++) {
                if (!players[p].getArmy()->isEmpty()) {
                    card builtCard = players[p].getArmy()->drawTopCard();

                    int randSector = rand() % 9;
                    square* sq = field.getSector(randSector);

                    sq->build(&builtCard);
                }
            }
            cout << "Randomly built 10 cards onto the map for Player " << (p + 1) << ".\n";
        } else {
            while (true) {
                string sectorLine, countLine;
                cout << "Enter sector IDs (0-8) as a comma-separated list (e.g. 0,4,8): ";
                getline(cin, sectorLine);
                cout << "Enter number of cards for each sector (must sum to 10, e.g. 3,4,3): ";
                getline(cin, countLine);

                vector<int> sectors;
                vector<int> counts;
                stringstream ssSec(sectorLine), ssCnt(countLine);
                string token;
                bool parseOk = true;

                while (getline(ssSec, token, ',')) {
                    try {
                        int s = stoi(token);
                        if (s < 0 || s > 8) parseOk = false;
                        sectors.push_back(s);
                    } catch (...) {
                        parseOk = false;
                    }
                }

                int sum = 0;
                while (getline(ssCnt, token, ',')) {
                    try {
                        int cnt = stoi(token);
                        if (cnt < 0) parseOk = false;
                        sum += cnt;
                        counts.push_back(cnt);
                    } catch (...) {
                        parseOk = false;
                    }
                }

                if (parseOk && !sectors.empty() && sectors.size() == counts.size() && sum == 10) {
                    for (size_t i = 0; i < sectors.size(); i++) {
                        square* sq = field.getSector(sectors[i]);
                        for (int c = 0; c < counts[i]; c++) {
                            if (!players[p].getArmy()->isEmpty()) {
                                card builtCard = players[p].getArmy()->drawTopCard();
                                sq->build(&builtCard);
                            }
                        }
                    }
                    break;
                }
                cout << "Invalid input. Make sure sector IDs are 0-8, lists match in length, and counts sum to 10.\n";
            }
        }

        // Draw starting hand of 5 cards
        for (int h = 0; h < 5; h++) {
            if (!players[p].getArmy()->isEmpty()) {
                players[p].getHand()->addCard(players[p].getArmy()->drawTopCard());
            }
        }
    }
}

void dealer::passTurn() {
    currentTurn = (currentTurn + direction + numPlayers) % numPlayers;
    
    if (skipTurn){
        cout << "Player " << (currentTurn + 1) << "'s turn is skipped \n";
        
        currentTurn = (currentTurn + direction + numPlayers) % numPlayers;
        skipTurn = false;
    }
    
    turn();
}

void dealer::turn() {
    if (checkEndCondition()) {
        endGame();
        return;
    }

    cout << "\n=====================================\n";
    cout << "           PLAYER " << (currentTurn + 1) << "'S TURN\n";
    cout << "=====================================\n";

    draw();
    askAction();
}

void dealer::draw() {
    deck* army = players[currentTurn].getArmy();
    deck* hand = players[currentTurn].getHand();

    if (army != nullptr && !army->isEmpty()) {
        card drawn = army->drawTopCard();
        hand->addCard(drawn);
        cout << "You drew: " << drawn << "\n";
    } else {
        cout << "Your army is empty! No card drawn.\n";
    }
}

void dealer::showMap() const {
    cout << "\n--- MAP (Format: [Sector ID : Cards Built]) ---\n";
    map& nonConstField = const_cast<map&>(field);

    for (int row = 0; row < 3; row++) {
        cout << "+------------+------------+------------+\n";
        for (int col = 0; col < 3; col++) {
            int sectorID = row * 3 + col;
            int built = nonConstField.getSector(sectorID)->getCardsBuilt();
            cout << "|  [" << sectorID << " : " << built << (built < 10 ? " " : "") << "]  ";
        }
        cout << "|\n";
    }
    cout << "+------------+------------+------------+\n";
}

void dealer::showHand() const {
    deck* hand = players[currentTurn].getHand();
    cout << "\n--- YOUR HAND (" << hand->getNumCards() << " cards) ---\n";
    hand->printDeck(cout);
}

void dealer::askAction() {
    showMap();
    showHand();

    deck* hand = players[currentTurn].getHand();
    int choice = 0;

    while (true) {
        cout << "\nChoose an action:\n";
        cout << "1. Build\n";
        cout << "2. Battle\n";
        cout << "3. Pass\n";
        cout << "Enter choice (1-3): ";

        if (!(cin >> choice) || choice < 1 || choice > 3) {
            cout << "Invalid action. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            // BUILD
            if (hand->isEmpty()) {
                cout << "Your hand is empty! You cannot build.\n";
                continue;
            }
            int sectorID = -1, numToBuild = 0;
            cout << "Enter sector ID to build on (0-8): ";
            cin >> sectorID;
            cout << "How many cards from your hand do you want to build? (1-" << hand->getNumCards() << "): ";
            cin >> numToBuild;

            if (sectorID < 0 || sectorID > 8 || numToBuild < 1 || numToBuild > hand->getNumCards()) {
                cout << "Invalid sector or card count. Try again.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            card* cardsToPlay = new card[numToBuild];
            for (int i = 0; i < numToBuild; i++) {
                showHand();
                int cardIdx = -1;
                while (true) {
                    cout << "Select card index to build (" << (i + 1) << "/" << numToBuild << "): ";
                    if (cin >> cardIdx && cardIdx >= 0 && cardIdx < hand->getNumCards()) {
                        cardsToPlay[i] = hand->drawCard(cardIdx);
                        break;
                    }
                    cout << "Invalid card index.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }

            // build each selected card onto the square       
            for (int i = 0; i < numToBuild; i++){
                players[currentTurn].build(field, sectorID, &cardsToPlay[i]);
            }
            
            delete[] cardsToPlay;
            
            break;

        } else if (choice == 2) {
            // battle
            if (hand->isEmpty()) {
                cout << "Your hand is empty! You cannot battle.\n";
                continue;
            }
            int sectorID = -1, cardIdx = -1;
            cout << "Enter sector ID to declare battle on (0-8): ";
            cin >> sectorID;
            cout << "Enter index of card from hand to declare with: ";
            cin >> cardIdx;

            if (sectorID < 0 || sectorID > 8 || cardIdx < 0 || cardIdx >= hand->getNumCards()) {
                cout << "Invalid sector or card index. Try again.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            card declaredCard = hand->drawCard(cardIdx);
            players[currentTurn].battle(field, sectorID, declaredCard);
            break;

        } else if (choice == 3) {
            // pass
            cout << "Player " << (currentTurn + 1) << " passed their turn.\n";
            players[currentTurn].pass();
            break;
        }
    }

    passTurn();
}

void dealer::reverseDirection(){
    direction *= -1;
}

void dealer::skipNextTurn(){
    skipTurn = true;
}

bool dealer::checkEndCondition() {
    for (int i = 0; i < numPlayers; i++) {
        bool handEmpty = (players[i].getHand() == nullptr || players[i].getHand()->isEmpty());
        bool armyEmpty = (players[i].getArmy() == nullptr || players[i].getArmy()->isEmpty());
        if (handEmpty && armyEmpty) {
            return true;
        }
    }
    return false;
}

void dealer::endGame() {
    cout << "\n=====================================\n";
    cout << "              GAME OVER             \n";
    cout << "=====================================\n";

    int maxCards = -1;
    int winnerIdx = -1;
    bool tie = false;

    for (int i = 0; i < numPlayers; i++) {
        int score = players[i].getVictory();
        cout << "Player " << (i + 1) << " Victory Pile: " << score << " cards\n";
        if (score > maxCards) {
            maxCards = score;
            winnerIdx = i;
            tie = false;
        } else if (score == maxCards) {
            tie = true;
        }
    }

    if (tie) {
        cout << "\nIt's a tie with " << maxCards << " cards!\n";
    } else {
        cout << "\nPlayer " << (winnerIdx + 1) << " wins with " << maxCards << " cards!\n";
    }

    char playAgain;
    cout << "\nWould you like to play again? (y/n): ";
    cin >> playAgain;

    if (playAgain == 'y' || playAgain == 'Y') {
        delete[] players;
        players = nullptr;

        currentTurn = -1;
        for (int s = 0; s < 9; s++) {
            field.getSector(s)->setCardsBuilt(0);
        }

        startGame();
    } else {
        cout << "Thanks you for playing\n";
    }
}
