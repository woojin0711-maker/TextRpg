#pragma once
#include "Player.h"

// 도적은 Player를 상속하고, 생성 시 방어력 보너스를 받습니다.
class Thief : public Player {
public:
    Thief(std::string name, int level, int hp, int mp, int power, int defense);
	void attack(Monster** monster) override;
};