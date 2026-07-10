#pragma once
#include "Player.h"

// 궁수는 Player를 상속하고, 생성 시 공격력 보너스를 받습니다.
class Archer : public Player {
public:
    Archer(std::string name, int level, int hp, int mp, int power, int defense);
	void attack(Monster** monster) override;
};