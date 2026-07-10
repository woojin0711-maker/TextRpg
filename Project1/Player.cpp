#include "Player.h"
#include <iostream>

// 직업 클래스에서 전달한 최종 능력치를 Player에 저장합니다.
Player::Player(std::string name, std::string job, int level, int hp, int mp, int power, int defense) {
    this->name = name;
    this->job = job;
    this->level = level;
    this->exp = 0;
    this->maxExp = level * 100;
    this->hp = hp;
    this->maxHp = hp;
    this->mp = mp;
    this->maxMp = mp;
    this->power = power;
    this->defense = defense;
}

void Player::printPlayerStatus() const {
    std::cout << "====================================\n";
    std::cout << name << "의 상태\n";
    std::cout << "====================================\n";
    std::cout << "직업 : " << job << "\n";
    std::cout << "레벨 : " << level << "\n";
    std::cout << "경험치 : " << exp << " / " << maxExp << "\n";
    std::cout << "HP : " << hp << " / " << maxHp << "       MP : " << mp << " / " << maxMp << "\n";
    std::cout << "공격력 : " << power << "    방어력 : " << defense << "\n";
    std::cout << "====================================\n";
}

// 몬스터 처치 경험치를 누적하고, 필요 경험치를 넘으면 자동으로 레벨업합니다.
void Player::addExp(int amount) {
    exp += amount;
    std::cout << "-> 경험치 " << amount << " 획득! (" << exp << " / " << maxExp << ")\n";

    while (exp >= maxExp) {
        exp -= maxExp;
        levelUp();
    }
}

void Player::levelUp() {
    level++;
    maxExp = level * 100;
    maxHp += 20;
    maxMp += 10;
    hp = maxHp;
    mp = maxMp;
    power += 5;
    defense += 3;

    std::cout << "★ 레벨업! 현재 레벨: " << level << "\n";
    std::cout << "최대 HP +20, 최대 MP +10, 공격력 +5, 방어력 +3\n";
    std::cout << "HP와 MP가 모두 회복되었습니다.\n";
    std::cout << "다음 레벨까지 필요한 경험치: " << maxExp << "\n";
}