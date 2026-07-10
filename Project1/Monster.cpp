#include "Monster.h"
#include <iostream>

Monster::Monster(std::string name, int dropItemCode, int level, int hp, int power, int defense, int expReward) {
	this->name = name;
	this->dropItemCode = dropItemCode;
	this->level = level;
	this->hp = hp;
	this->power = power;
	this->defense = defense;
	this->expReward = expReward;
}

void Monster::printMonsterStatus() const {
	std::cout << "====================================\n";
	std::cout << name << "의 상태\n";
	std::cout << "====================================\n";
	std::cout << "레벨 : " << level << "\n";
	std::cout << "HP : " << hp << "\n";
	std::cout << "공격력 : " << power << "\n";
	std::cout << "방어력 : " << defense << "\n";
	std::cout << "처치 경험치 : " << expReward << "\n";
	std::cout << "드랍 아이템 : " << getDropItemName() << "\n";
	std::cout << "====================================\n";
}

void Monster::attack(Player* player) {
	std::cout << name << "이(가) 공격합니다!\n";
}