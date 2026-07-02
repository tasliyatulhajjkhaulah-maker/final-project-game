#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>

#include "Peluru.h"
#include "Zombie.h"
#include "Player.h"
#include "Room.h"
#include "SoundManager.h"

using namespace std;

enum class GameState { MENU, PLAYING, GAMEOVER, WIN };

class Game {
public:
    Game();
    void run();

private:
    sf::RenderWindow window;
    GameState state;
    int score;
    int amunisi;
    int amunisiPerRonde;
    int rondeSekarang;     
    static const int TOTAL_RONDE = 5;
    sf::Font font;

    sf::Text menuText;
    sf::Text playBottonText;
    sf::Text exitBottonText;
    sf::Text scoreText;
    sf::Text ammoText;
    sf::Text rondeText;
    sf::Text gameOverText;
    sf::Text winText;
    sf::Text instruksiText;
    
    sf::RectangleShape playBotton;
    sf::RectangleShape exitBotton;
    sf::CircleShape crosshair;

    sf::Texture textureZombie;
    sf::Texture textureDinding;
    sf::Texture texturePlayer;

    Player player;
    vector<Peluru> peluruList;
    Zombie zombie; 
    bool zombieHidup;
    Room room;

    SoundManager soundManager;

    void setupUI();
    void mulaiRondeBaru();      
    sf::Vector2f cariPosisiSpawnValid(); 

    void processEvents();
    void update();
    void render();

    void shoot();
    void resetGame(); 
};
