#pragma once
#include "Player.h"

// 마법사는 Player를 상속하고, 생성 시 MP 보너스를 받습니다.
class Magician : public Player {
public:
    Magician(std::string name, int level, int hp, int mp, int power, int defense);
    void attack(Monster** monster) override;
};