#pragma once
#include <SFML/Graphics.hpp>
#include <cstdlib>

using namespace std;

enum class ZombieBehavior { STATIC, PACING };

class Zombie {
public:
    sf::Sprite sprite;
    ZombieBehavior behavior;

private:
    float pacingSpeed;     
    float pacingRange;     
    float originX;         
    int   direction;       

public:
    Zombie(sf::Vector2f pos, const sf::Texture& texture, ZombieBehavior behavior,
        sf::Vector2f ukuranTarget = { 50.f, 50.f },
           float pacingSpeed = 1.f, float pacingRange = 60.f)
        : sprite ( texture ),
          behavior(behavior),
          pacingSpeed(pacingSpeed),
          pacingRange(pacingRange),
          originX(pos.x),
          direction(1)
    {
        sf::Vector2u ukuranAsli = texture.getSize ();
        sprite.setOrigin ( {static_cast<float>(ukuranAsli.x)/2.f,
                            static_cast<float>(ukuranAsli.y)/2.f});

        if ( ukuranAsli.x > 0 && ukuranAsli.y > 0 ) {
            sprite.setScale ( { ukuranTarget.x/static_cast<float>(ukuranAsli.x),
                                ukuranTarget.y/static_cast<float>(ukuranAsli.y) });
        }
    sprite.setPosition (pos);
    }

    void update() {
        if (behavior == ZombieBehavior::STATIC) return;

        sprite.move({pacingSpeed * static_cast<float>(direction), 0.f});

        float currentX = sprite.getPosition().x;
        if (currentX >= originX + pacingRange) {
            direction = -1;
        } else if (currentX <= originX - pacingRange) {
            direction = 1;
        }
    }

    static Zombie createRandomBehavior(sf::Vector2f pos, const sf::Texture& texture ) {
        ZombieBehavior b = (rand() % 2 == 0) ? ZombieBehavior::STATIC : ZombieBehavior::PACING;
        return Zombie(pos, texture, b);
    }
};
