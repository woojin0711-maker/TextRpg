#pragma once
#include "Player.h"
#include <iostream>
#include "Item.h"

// 몬스터 생성에 필요한 원본 데이터입니다.
// dropItemCode는 Item.h의 items 배열 인덱스와 연결됩니다.
struct MonsterData {
	std::string name;
	int dropItemCode;
	int level;
	int hp;
	int power;
	int defense;
	int expReward;
};

// 랜덤 몬스터 생성 시 이 테이블에서 하나를 뽑습니다.
// 형식: {이름, 드랍 아이템 코드, 레벨, HP, 공격력, 방어력, 처치 경험치}
const std::vector<MonsterData> monsterTable = {
	{"슬라임", 2, 1, 10, 5, 5, 25},
	{"큰 슬라임", 2, 2, 18, 8, 6, 40},
	{"해골 병사", 3, 2, 25, 12, 8, 55},
	{"떠돌이 검사", 4, 3, 35, 16, 10, 75},
	{"미믹 상자", 5, 4, 45, 20, 14, 100},
	{"그림자 마법사", 6, 5, 55, 26, 12, 130},
	{"화염 정령", 7, 6, 70, 32, 18, 165},
	{"돌 수호자", 8, 7, 90, 38, 25, 210}
};

class Monster {
private:
	std::string name;
	int dropItemCode;
	int level;
	int hp;
	int power;
	int defense;
	int expReward;

public:
	Monster(std::string name, int dropItemCode, int level, int hp, int power, int defense, int expReward);
	void printMonsterStatus() const;
	void attack(Player* player);

	int getHp() const { return  hp; };
	int getPower() const { return power; };
	int getDefense() const { return defense; };
	int getExpReward() const { return expReward; };
	std::string getName() const { return name; };
	int getDropItemCode() const { return dropItemCode; };

	// 몬스터가 가진 아이템 코드를 실제 아이템 정보로 변환합니다.
	std::string getDropItemName() const { return items[dropItemCode].name; };
	int getDropItemPrice() const { return items[dropItemCode].price; };

	void setHp(int newHp) { hp = newHp; };

	virtual ~Monster() = default;
};