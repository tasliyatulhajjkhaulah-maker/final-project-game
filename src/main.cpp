#include "Game.h"
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(static_cast<unsigned>(time(NULL)));
    Game game;
    game.run();
    return 0;
}
