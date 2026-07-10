#include "Magician.h"
#include "Monster.h"
#include <iostream>

Magician::Magician(std::string name, int level, int hp, int mp, int power, int defense)
    : Player(name, "마법사", level, hp, mp + 30, power, defense) {
}

void Magician::attack(Monster** monster) {
    int hitCount = 1;
    int damagePerHit = getPower() - (*monster)->getDefense();
    if (damagePerHit < 1) {
        damagePerHit = 1;
    }

    (*monster)->setHp((*monster)->getHp() - damagePerHit * hitCount);
    std::cout << "[마법사] 파이어볼 발사! -> " << (*monster)->getName() << "에게 " << damagePerHit << " 데미지!\n";
}