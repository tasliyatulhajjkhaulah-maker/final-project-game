#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>

using namespace std;


class Player {
private: 
static sf::Texture loadTextureFile (const string& path) {
    sf::Texture tex;
    if (!tex.loadFromFile (path)) {
        cout<< "Gagal load texture" << path << endl;
    }
    return tex;
}
public:
    sf::Texture texture;
    sf::Sprite sprite;

    Player (const string& texturePath, sf::Vector2f pos, sf::Vector2f ukuranTarget = {50.5, 50.f} )
    : texture (loadTextureFile (texturePath)),
    sprite (texture)
    {
        sf::Vector2u ukuranAsli = texture.getSize();
        sprite.setOrigin ({static_cast<float>(ukuranAsli.x)/2.f,
                          static_cast<float>(ukuranAsli.y)/2.f});

    if (ukuranAsli.x > 0 && ukuranAsli.y > 0) {
        sprite.setScale ( { ukuranTarget.x / static_cast<float>(ukuranAsli.x),
                            ukuranTarget.y / static_cast<float>(ukuranAsli.y) } );
}
sprite.setPosition ( pos );

cout << " ukuran texture asli: " << ukuranAsli.x << "x" << ukuranAsli.y << endl;
cout << " posisi target: " << pos.x << ", " << pos.y << endl;
cout << " posisi sprite setelah set: " << sprite.getPosition().x << ", " << sprite.getPosition().y << endl;
cout << " origin sprite: " << sprite.getOrigin().x << ", " << sprite.getOrigin().y << endl;
}

    void aimAt(sf::Vector2i mouseScreenPos) {
        sf::Vector2f pos = sprite.getPosition();
        float dx = static_cast<float>(mouseScreenPos.x) - pos.x;
        float dy = static_cast<float>(mouseScreenPos.y) - pos.y;
        float angleDeg = atan2(dy, dx) * 180.f / 3.14159f;
        sprite.setRotation(sf::degrees(angleDeg));
    }

   
    sf::Vector2f directionTo(sf::Vector2i mouseScreenPos) const {
        sf::Vector2f pos = sprite.getPosition();
        float dx = static_cast<float>(mouseScreenPos.x) - pos.x;
        float dy = static_cast<float>(mouseScreenPos.y) - pos.y;
        float dist = sqrt(dx * dx + dy * dy);
        if (dist == 0.f) return {0.f, -1.f}; 
        return {dx / dist, dy / dist};
    }

    sf::Vector2f getPosition() const {
        return sprite.getPosition();
    }
};
