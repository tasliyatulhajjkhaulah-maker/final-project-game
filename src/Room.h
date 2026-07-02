#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

using namespace std;

enum class RoomLayout { KOTAK, L_SHAPE, PENGHALANG_TENGAH };

class Room {
public:
    vector<sf::RectangleShape> dindingList;
    sf::FloatRect playArea; 

    Room() = default;

    void build(RoomLayout layout, sf::Vector2f areaPos, sf::Vector2f areaSize,
    const sf::Texture* texture = nullptr ) {
        dindingList.clear();
        playArea = sf::FloatRect(areaPos, areaSize);

        const float tebal = 20.f;

        addWall({areaPos.x, areaPos.y}, {areaSize.x, tebal}, texture );                       // atas
        addWall({areaPos.x, areaPos.y + areaSize.y - tebal}, {areaSize.x, tebal}, texture );   // bawah
        addWall({areaPos.x, areaPos.y}, {tebal, areaSize.y}, texture );                        // kiri
        addWall({areaPos.x + areaSize.x - tebal, areaPos.y}, {tebal, areaSize.y}, texture );   // kanan

        if (layout == RoomLayout::L_SHAPE) {

            float blokW = areaSize.x * 0.45f;
            float blokH = areaSize.y * 0.45f;
            addWall({areaPos.x + areaSize.x - tebal - blokW, areaPos.y + tebal},
                    {blokW, blokH}, texture );
        }
        else if (layout == RoomLayout::PENGHALANG_TENGAH) {
            float penghalangW = 20.f;
            float penghalangH = areaSize.y * 0.5f;
            float px = areaPos.x + areaSize.x / 2.f - penghalangW / 2.f;
            float py = areaPos.y + areaSize.y / 2.f - penghalangH / 2.f;
            addWall({px, py}, {penghalangW, penghalangH}, texture );
        }
    }

    void draw(sf::RenderWindow& window) const {
        for (auto& d : dindingList) {
            window.draw(d);
        }
    }

private:
    void addWall(sf::Vector2f pos, sf::Vector2f size, const sf::Texture* texture ) {
        sf::RectangleShape wall;
        wall.setPosition(pos);
        wall.setSize(size);

    if ( texture != nullptr ) {
        wall.setTexture ( texture );
        wall.setTextureRect ( sf::IntRect ( { 0, 0 },
        { static_cast<int>( texture -> getSize ().x ), 
        static_cast<int>( texture -> getSize ().y )}));
    } 
      else { 
        wall.setFillColor(sf::Color(120, 80, 40)); //coklat
       } 
        dindingList.push_back(wall);
    }
};
