#include <iostream>
#include "uno.h"
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <sstream>
using namespace std;

int main() {
    // Create a game with 2 players
    UNOGame game(2);

    // Initialize with fixed seed 1234
    game.initialize();

    // Print initial state
    cout << game.getState() << endl;

    // Play turns until game over
    while (!game.isGameOver()) {
        game.playTurn();
        cout << game.getState() << endl;
    }

    cout << "Winner is Player " << game.getWinner() << "!" << endl;

    return 0;
}
