#include "Archer.h"
#include "Monster.h"
#include <iostream>

Archer::Archer(std::string name, int level, int hp, int mp, int power, int defense)
	: Player(name, "±Ã¼ö", level, hp, mp, power + 30, defense) {
}

void Archer::attack(Monster** monster) {
	int hitCount = 3;
	int damagePerHit = (getPower() / 2) - (*monster)->getDefense();
	if (damagePerHit < 1) {
		damagePerHit = 1;
	}

	(*monster)->setHp((*monster)->getHp() - damagePerHit * hitCount);
	std::cout << "[±Ã¼ö] È­»ìÀ» ½ð´Ù! -> " << (*monster)->getName() << "¿¡°Ô " << damagePerHit << " µ¥¹ÌÁö! (x" << hitCount << ")\n";
}