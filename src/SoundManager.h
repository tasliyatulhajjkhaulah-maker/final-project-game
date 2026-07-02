#pragma once
#include <SFML/Audio.hpp>
#include <iostream>
#include <optional>

using namespace std;

class SoundManager {
public:
    sf::SoundBuffer bufferTembak;
    sf::SoundBuffer bufferKena;
    sf::SoundBuffer bufferZombie;

    optional<sf::Sound> soundTembak;
    optional<sf::Sound> soundKena;
    optional<sf::Sound> soundZombie;

    SoundManager() {
        bool okTembak = bufferTembak.loadFromFile("sounds/tembak.wav");
        bool okKena = bufferKena.loadFromFile("sounds/kena.wav");
        bool okZombie = bufferZombie.loadFromFile("sounds/zombie.wav");

        if (!okTembak) {
            cout << "Gagal load sounds/tembak.wav" << endl;
        } else {
            soundTembak.emplace(bufferTembak);
        }

        if (!okKena) {
            cout << "Gagal load sounds/kena.wav" << endl;
        } else {
            soundKena.emplace(bufferKena);
        }

        if (!okZombie) {
            cout << "Gagal load sounds/zombie.wav" << endl;
        } else {
            soundZombie.emplace(bufferZombie);
            soundZombie->setLooping(true); 
        }
    }

    void playTembak() {
        if (soundTembak.has_value()) {
            soundTembak->play();
        }
    }

    void playKena() {
        if (soundKena.has_value()) {
            soundKena->play();
        }
    }

    void playZombie () {
        if (soundZombie.has_value()) {
            soundZombie->play();
            cout << "playZOmbie dipanggil, status: " << static_cast<int>(soundZombie->getStatus()) << endl;
         }
         else {
            cout<< "playZombie dipanggil tapi soundZOmbie KOSONG (load buffer gagal)" << endl;
         }
    }

    void stopZombie () {
        if (soundZombie.has_value()) {
            soundZombie->stop();
        }
    }
};
