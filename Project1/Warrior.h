#pragma once
#include "Player.h"

// 전사는 Player를 상속하고, 생성 시 HP 보너스를 받습니다.
class Warrior : public Player {
public:
	Warrior(std::string name, int level, int hp, int mp, int power, int defense);
	void attack(Monster** monster) override;
};