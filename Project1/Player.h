#pragma once
#include <string>

class Monster;

// 모든 직업이 공통으로 사용하는 플레이어 기본 클래스입니다.
// 직업마다 공격 방식이 다르므로 attack()을 순수 가상 함수로 둡니다.
class Player {
private:
    std::string name;
    std::string job;
    int level;
    int exp;
    int maxExp;
    int hp;
    int maxHp;
    int mp;
    int maxMp;
    int power;
    int defense;

    void levelUp();

public:
    Player(std::string name, std::string job, int level, int hp, int mp, int power, int defense);
    void printPlayerStatus() const;
    void addExp(int amount);
    virtual void attack(Monster** monster) = 0;
    virtual ~Player() {}

    std::string getJob() const { return job; }
	std::string getName() const { return name; }
    int getLevel() const { return level; }
    int getExp() const { return exp; }
    int getMaxExp() const { return maxExp; }
	int getHP() const { return hp; }
	int getMaxHP() const { return maxHp; }
	int getMP() const { return mp; }
	int getMaxMP() const { return maxMp; }
	int getHp() const { return hp; }
	int getPower() const { return power; }
	int getDefense() const { return defense; }
    void setHP(int newHp) { hp = newHp; }
    void setMP(int newMp) { mp = newMp; }
    void setHp(int newHp) { setHP(newHp); }
	void setmp(int newMp) { setMP(newMp); }
};