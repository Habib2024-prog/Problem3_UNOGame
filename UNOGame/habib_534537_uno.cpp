#include <iostream>
#include "uno.h"
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <sstream>

using namespace std;

class UNOGame_impl {
private:
    int numberOfPlayers;
    vector<vector<Card>> playersHands; 
    vector<Card> deck;
    vector<Card> discard;
    int currentPlayer;
    bool direction; // true = clockwise, false = counter-clockwise
    mt19937 rng;    // Random number generator

public:
    UNOGame_impl(int numPlayers)
        : numberOfPlayers(numPlayers),
          currentPlayer(0),
          direction(true),
          rng(1234) {}

    void initialize() {
        vector<string> colors = {"Red", "Green", "Blue", "Yellow"};

        // Create normal cards
        for (const auto& c : colors) {
            deck.push_back(Card{c, "0"});  // one zero per color
            for (int i = 1; i <= 9; i++) {
                deck.push_back(Card{c, to_string(i)});
                deck.push_back(Card{c, to_string(i)});
            }
            for (int i = 0; i < 2; i++) {
                deck.push_back(Card{c, "Skip"});
                deck.push_back(Card{c, "Reverse"});
                deck.push_back(Card{c, "Draw Two"});
            }
        }

        // Shuffle deck
        shuffle(deck.begin(), deck.end(), rng);

        // Deal 7 cards to each player
        playersHands.assign(numberOfPlayers, {});
        for (int i = 0; i < numberOfPlayers; i++) {
            for (int k = 0; k < 7; k++) {
                playersHands[i].push_back(deck.back());
                deck.pop_back();
            }
        }

        // Start discard pile
        discard.push_back(deck.back());
        deck.pop_back();
    }

    void playTurn() {
        Card currentCard = discard.back();
        vector<Card>& hand = playersHands[currentPlayer];

        int player_index = -1;

        // Try matching by color
        for (int i = 0; i < (int)hand.size(); i++) {
            if (hand[i].color == currentCard.color) {
                player_index = i;
                break;
            }
        }

        // Try matching by value
        if (player_index == -1) {
            for (int i = 0; i < (int)hand.size(); i++) {
                if (hand[i].value == currentCard.value) {
                    player_index = i;
                    break;
                }
            }
        }

        // If player has a valid card
        if (player_index != -1) {
            Card played = hand[player_index];
            discard.push_back(played);
            hand.erase(hand.begin() + player_index);

            // Handle special cards
            if (played.value == "Skip") {
                advancePlayer();
            } else if (played.value == "Reverse") {
                direction = !direction;
                if (numberOfPlayers == 2) {
                    advancePlayer();
                }
            } else if (played.value == "Draw Two") {
                int next = getNextPlayer();
                for (int i = 0; i < 2; i++) {
                    playersHands[next].push_back(deck.back());
                    deck.pop_back();
                }
                advancePlayer();
            }
        } else {
            // Draw a card if no valid play
            if (!deck.empty()) {
                Card drawn = deck.back();
                deck.pop_back();
                hand.push_back(drawn);

                if (drawn.color == currentCard.color || drawn.value == currentCard.value) {
                    discard.push_back(drawn);
                    hand.pop_back();
                }
            }
        }

        advancePlayer();
    }

    int getNextPlayer() const {
        if (direction) {
            return (currentPlayer + 1) % numberOfPlayers;
        } else {
            return (currentPlayer - 1 + numberOfPlayers) % numberOfPlayers;
        }
    }

    void advancePlayer() {
        currentPlayer = getNextPlayer();
    }

    bool isGameOver() const {
        for (int i = 0; i < numberOfPlayers; i++) {
            if (playersHands[i].empty()) return true;
        }
        return false;
    }

    int getWinner() const {
        for (int i = 0; i < numberOfPlayers; i++) {
            if (playersHands[i].empty()) return i+1;
        }
        return -1;
    }

    string getState() const {
        string dir = direction ? "Clockwise" : "Anti-Clockwise";
        string state = "Player " + to_string(currentPlayer+1) + "'s turn, Direction: " + dir +
                       ", Top: " + discard.back().toString() + ", PlayerCard: ";

        for (int i = 0; i < numberOfPlayers; i++) {
            state += "P" + to_string(i+1) + ":" + to_string(playersHands[i].size());
            if (i < numberOfPlayers - 1) state += ",";
        }
        return state;
    }
};

// ---- Wrapper for UNOGame ----
static UNOGame_impl* impl_ptr = nullptr;

UNOGame::UNOGame(int numPlayers) {
    impl_ptr = new UNOGame_impl(numPlayers);
}

void UNOGame::initialize() {
    impl_ptr->initialize();
}

void UNOGame::playTurn() {
    impl_ptr->playTurn();
}

bool UNOGame::isGameOver() const {
    return impl_ptr->isGameOver();
}

int UNOGame::getWinner() const {
    return impl_ptr->getWinner();
}

string UNOGame::getState() const {
    return impl_ptr->getState();
}


