#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <cmath>

using namespace std;

static const sf::Vector2f Game_pos = {50.f, 50.f};
static const sf::Vector2f Game_size = {1100.f, 700.f};

static sf::Texture loadTexture (const string& path) {
    sf::Texture texture;
    if ( !texture.loadFromFile ( path ) ) {
        cout<< "Load texture gagal" << path << endl;
    }
    return texture ;
} 

Game::Game()
    : window(sf::VideoMode({1200u, 1000u}), "Headshot Game"),
      state(GameState::MENU),
      score(0),
      amunisi(0),
      amunisiPerRonde(5),
      rondeSekarang(1),
      font(),
      menuText(font),
      playBottonText(font),
      exitBottonText(font),
      scoreText(font),
      ammoText(font),
      rondeText(font),
      gameOverText(font),
      winText(font),
      instruksiText(font),
      textureZombie ( loadTexture ("gambar/zombie.jpg" )),
      textureDinding ( loadTexture ( "gambar/dinding.jpg")),
      player("gambar/player.jpg",
               {static_cast<float>(Game_pos
            .x + 60.f ), static_cast<float>(Game_pos
            .y + Game_size.y/2.f )} ),
      zombie ( { 0.f, 0.f }, textureZombie, ZombieBehavior::STATIC), 
      zombieHidup(false),
      soundManager ()

{
    window.setMouseCursorVisible(false);

    if (!font.openFromFile("arial.ttf")) {
        cout << "Gagal meload font! Pastikan ada arial.ttf di folder direktori!" << endl;
    }

    setupUI();
    // Catatan: ronde baru pertama kali baru dimulai saat user klik PLAY
    // (lihat processEvents -> resetGame() dipanggil saat itu), bukan
    // langsung di constructor, supaya player bisa lihat menu dulu.
}

void Game::setupUI() {
    crosshair.setRadius(8.f);
    crosshair.setOrigin({8.f, 8.f});
    crosshair.setFillColor(sf::Color::Transparent);
    crosshair.setOutlineThickness(2.f);
    crosshair.setOutlineColor(sf::Color::White);

    playBotton.setSize({220.f, 55.f});
    playBotton.setPosition({290.f, 400.f});
    playBotton.setFillColor(sf::Color(60, 60, 60));

    playBottonText.setString("PLAY");
    playBottonText.setCharacterSize(30);
    playBottonText.setPosition({340.f, 410.f});
    playBottonText.setFillColor(sf::Color::White);

    exitBotton.setSize({220.f, 55.f});
    exitBotton.setPosition({290.f, 470.f});
    exitBotton.setFillColor(sf::Color(60, 60, 60));

    exitBottonText.setString("EXIT");
    exitBottonText.setCharacterSize(30);
    exitBottonText.setPosition({340.f, 480.f});
    exitBottonText.setFillColor(sf::Color::White);

    scoreText.setCharacterSize(24);
    scoreText.setPosition({20.f, 20.f});
    scoreText.setFillColor(sf::Color::White);

    ammoText.setCharacterSize(24);
    ammoText.setPosition({20.f, 50.f});
    ammoText.setFillColor(sf::Color::White);

    rondeText.setCharacterSize(24);
    rondeText.setPosition({20.f, 80.f});
    rondeText.setFillColor(sf::Color::White);

    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(50);
    gameOverText.setPosition({400.f, 300.f});
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setStyle(sf::Text::Bold);

    winText.setString("MENANG!");
    winText.setCharacterSize(50);
    winText.setPosition({420.f, 300.f});
    winText.setFillColor(sf::Color::Green);
    winText.setStyle(sf::Text::Bold);

    instruksiText.setCharacterSize(20);
    instruksiText.setFillColor(sf::Color(200, 200, 200));
    instruksiText.setPosition({400.f, 400.f});
}

sf::Vector2f Game::cariPosisiSpawnValid() {
    const int maxCoba = 100;
    const float ukuranZombie = 40.f;

    for (int i = 0; i < maxCoba; i++) {
        float margin = 30.f; // jarak aman dari tepi playArea
        float x = room.playArea.position.x + margin + static_cast<float>(rand() % static_cast<int>(room.playArea.size.x - margin * 2.f));
        float y = room.playArea.position.y + margin + static_cast<float>(rand() % static_cast<int>(room.playArea.size.y - margin * 2.f));

        sf::FloatRect calon({x, y}, {ukuranZombie, ukuranZombie});

        bool valid = true;
        for (auto& dinding : room.dindingList) {
            if (calon.findIntersection(dinding.getGlobalBounds()).has_value()) {
                valid = false;
                break;
            }
        }

        sf::Vector2f playerPos = player.getPosition();
        float distKePlayer = sqrt(
            (x - playerPos.x) * (x - playerPos.x) + (y - playerPos.y) * (y - playerPos.y));
        if (distKePlayer < 150.f) valid = false;

        if (valid) return {x, y};
    }
    return {room.playArea.position.x + room.playArea.size.x / 2.f,
            room.playArea.position.y + room.playArea.size.y / 2.f};
}

void Game::mulaiRondeBaru() {
  
    RoomLayout layoutTerpilih = static_cast<RoomLayout>(rand() % 3);
    room.build(layoutTerpilih, Game_pos
    , Game_size, &textureDinding);

    sf::Vector2f posZombie = cariPosisiSpawnValid();

    ZombieBehavior behaviorZombie = (rand() % 2 == 0) ? ZombieBehavior::STATIC : ZombieBehavior::PACING;
    zombie = Zombie(posZombie, textureZombie, behaviorZombie);
    zombieHidup = true;
    
    soundManager.playZombie();
}

void Game::run() {
    window.setFramerateLimit(60);
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    while (const optional event = window.pollEvent()) {

        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        sf::Vector2f mousePos = sf::Vector2f(sf::Mouse::getPosition(window));

        if (state == GameState::MENU) {
            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    if (playBotton.getGlobalBounds().contains(mousePos)) {
                        resetGame();
                        state = GameState::PLAYING;
                    }
                    if (exitBotton.getGlobalBounds().contains(mousePos)) {
                        window.close();
                    }
                }
            }
        }
        else if (state == GameState::PLAYING) {
            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    shoot();
                }
            }
        }
        else if (state == GameState::GAMEOVER || state == GameState::WIN) {
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    resetGame();
                    state = GameState::PLAYING;
                }
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    resetGame();
                    state = GameState::MENU;
                }
            }
        }
    }
}

void Game::shoot() {
    if (amunisi <= 0) return;

    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f dir = player.directionTo(mousePos);
    peluruList.push_back(Peluru(player.getPosition(), dir, 10.f));
    amunisi--;

    soundManager.playTembak ();
}

void Game::resetGame() {
    soundManager.stopZombie ();
    score = 0;
    rondeSekarang = 1;
    amunisi = amunisiPerRonde;
    mulaiRondeBaru();
}

void Game::update() {
    sf::Vector2f mousePos = sf::Vector2f(sf::Mouse::getPosition(window));
    crosshair.setPosition(mousePos);

   

    if (state == GameState::PLAYING) {
        sf::Vector2i mouseIPos = sf::Mouse::getPosition(window);
        player.aimAt(mouseIPos);

        if (zombieHidup) {
            zombie.update();
        }

        for (size_t i = 0; i < peluruList.size(); i++) {
            peluruList[i].update(room.dindingList);

            if (peluruList[i].shouldDespawn()) {
                peluruList.erase(peluruList.begin() + i);
                i--;
                continue;
            }
            auto bulletBounds = peluruList[i].shape.getGlobalBounds();
            auto zombieBounds = zombie.sprite.getGlobalBounds();
            if (zombieHidup && bulletBounds.findIntersection (zombieBounds).has_value()) {
                score += 10;
                zombieHidup = false;
                peluruList.erase(peluruList.begin() + i);
                i--;
                soundManager.stopZombie ();
                soundManager.playKena ();
                continue;
            }
        }

        if (!zombieHidup) {
            if (rondeSekarang >= TOTAL_RONDE) {
                state = GameState::WIN;
                instruksiText.setString("\nFinal Score : " + to_string(score) + "\n[ ENTER ] => Restart \n [ ESC ] => Menu");
            } else {
                rondeSekarang++;
                mulaiRondeBaru();
            }
        }
        else if (amunisi <= 0 && peluruList.empty()) {
            state = GameState::GAMEOVER;
            soundManager.stopZombie();
            instruksiText.setString("Amunisi habis di ronde " + to_string(rondeSekarang) +
                                    "\nFinal Score : " + to_string(score) +
                                    "\n[ENTER] => Main Lagi \n [ESC] => Menu");
        }
        else if ( amunisi <= 0) {
            static int debugCounter =0;
            debugCounter++;
            if ( debugCounter %60 == 0 ) { cout << "Amunisi habis" << peluruList.size() << endl; }
        }

        scoreText.setString("Score: " + to_string(score));
        ammoText.setString("Amunisi: " + to_string(amunisi));
        rondeText.setString("Ronde: " + to_string(rondeSekarang) + " / " + to_string(TOTAL_RONDE));
    }
}

void Game::render() {
    window.clear(sf::Color(25, 25, 25));

    if (state == GameState::MENU) {
        window.draw(menuText);
        window.draw(playBotton);
        window.draw(playBottonText);
        window.draw(exitBotton);
        window.draw(exitBottonText);
    }
    else if (state == GameState::PLAYING) {
        room.draw(window);
        if (zombieHidup) window.draw(zombie.sprite);
        for (auto& b : peluruList) window.draw(b.shape);
        window.draw(player.sprite);
        window.draw(scoreText);
        window.draw(ammoText);
        window.draw(rondeText);
    }
    else if (state == GameState::GAMEOVER) {
        window.draw(gameOverText);
        window.draw(instruksiText);
    }
    else if (state == GameState::WIN) {
        window.draw(winText);
        window.draw(instruksiText);
    }

    window.draw(crosshair);
    window.display();
}
