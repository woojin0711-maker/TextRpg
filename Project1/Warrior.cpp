#include "Warrior.h"
#include "Monster.h"
#include <iostream>

Warrior::Warrior(std::string name, int level, int hp, int mp, int power, int defense)
	: Player(name, "전사", level, hp + 30, mp, power, defense) {
}

void Warrior::attack(Monster** monster) {
	int hitCount = 1;
	int damagePerHit = getPower() - (*monster)->getDefense();
	if (damagePerHit < 1) {
		damagePerHit = 1;
	}

	(*monster)->setHp((*monster)->getHp() - damagePerHit * hitCount);
	std::cout << "[전사] 장검을 휘두른다! -> " << (*monster)->getName() << "에게 " << damagePerHit << " 데미지!\n";
}