#include "Thief.h"
#include "Monster.h"
#include <iostream>

Thief::Thief(std::string name, int level, int hp, int mp, int power, int defense)
    : Player(name, "도적", level, hp, mp, power, defense + 30) {
}

void Thief::attack(Monster** monster) {
    int hitCount = 5;
    int damagePerHit = (getPower() * 2 / 5) - (*monster)->getDefense();
    if (damagePerHit < 1) {
        damagePerHit = 1;
    }

    (*monster)->setHp((*monster)->getHp() - damagePerHit * hitCount);
    std::cout << "[도적] 단검을 찌른다! -> " << (*monster)->getName() << "에게 " << damagePerHit << " 데미지! (x" << hitCount << ")\n";
}