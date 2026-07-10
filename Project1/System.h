#pragma once
#include <algorithm>
#include <iostream>
#include <limits>
#include <memory>
#include <random>
#include <string>
#include <vector>
#include "Item.h"
#include "Player.h"
#include "Monster.h"
#include "Inventory.h"

// 전투/던전 메뉴에서 사용하는 입력 함수입니다.
inline int systemChoice(int countFirst, int countLast) {
	int choice = -1;

	while (choice < countFirst || choice > countLast) {
		if (!(std::cin >> choice)) {
			std::cout << "숫자만 입력해주세요.\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			choice = -1;
			continue;
		}

		if (choice < countFirst || choice > countLast) {
			std::cout << countFirst << "부터 " << countLast << "까지 입력해주세요.\n";
		}
	}

	return choice;
}

// monsterTable에서 무작위 몬스터 데이터를 하나 골라 실제 Monster 객체로 만듭니다.
inline Monster spawnRandomMonster() {
	static std::random_device rd;
	static std::mt19937 generator(rd());

	std::uniform_int_distribution<std::size_t> randomIndex(0, monsterTable.size() - 1);
	const MonsterData& data = monsterTable[randomIndex(generator)];

	return Monster(data.name, data.dropItemCode, data.level, data.hp, data.power, data.defense, data.expReward);
}

// 전투 중 선택한 포션을 사용하고, 사용한 아이템은 인벤토리에서 제거합니다.
inline bool useBattleItem(Player& player, Inventory<Item>& inventory) {
	if (inventory.GetSize() == 0) {
		std::cout << "인벤토리가 비어 있습니다.\n";
		return false;
	}

	std::cout << "[ 인벤토리 ]\n";
	for (int i = 0; i < inventory.GetSize(); i++) {
		const Item* item = inventory.GetItem(i);
		std::cout << i + 1 << ". " << item->name << " (" << item->price << "G)\n";
	}

	std::cout << "사용할 아이템 번호: ";
	int itemNumber = systemChoice(1, inventory.GetSize());
	int itemIndex = itemNumber - 1;
	Item* selectedItem = inventory.GetItem(itemIndex);
	if (selectedItem == nullptr) {
		std::cout << "잘못된 아이템 번호입니다.\n";
		return false;
	}

	if (selectedItem->name == "HP 포션") {
		int beforeHp = player.getHP();
		player.setHP(std::min(player.getHP() + 50, player.getMaxHP()));
		std::cout << "* HP 포션 사용! HP 50 회복 (" << beforeHp << " -> " << player.getHP() << ")\n";
		inventory.RemoveAt(itemIndex);
		return true;
	}

	if (selectedItem->name == "MP 포션") {
		int beforeMp = player.getMP();
		player.setMP(std::min(player.getMP() + 50, player.getMaxMP()));
		std::cout << "* MP 포션 사용! MP 50 회복 (" << beforeMp << " -> " << player.getMP() << ")\n";
		inventory.RemoveAt(itemIndex);
		return true;
	}

	std::cout << "전투 중 사용할 수 없는 아이템입니다.\n";
	return false;
}

// 전투 한 턴을 처리합니다.
// 반환값: 0 = 전투 계속, 1 = 플레이어 승리, 2 = 플레이어 패배
inline int battle(Player& player, Monster& monster, Inventory<Item>& inventory) {
	std::cout << "--- 플레이어 턴 ---\n";
	std::cout << "1. 공격\n";
	std::cout << "2. 아이템 사용\n";
	std::cout << "선택: ";

	int choice = systemChoice(1, 2);
	if (choice == 1) {
		Monster* monsterPtr = &monster;
		int beforeHp = monster.getHp();

		// 실제 공격 방식과 데미지 계산은 직업별 attack(Monster** monster)에서 처리합니다.
		player.attack(&monsterPtr);
		std::cout << monster.getName() << " HP: " << beforeHp << " -> " << monster.getHp();
		if (monster.getHp() <= 0) {
			std::cout << " (사망)\n";
			std::cout << "★ 전투 승리!\n";
			std::cout << "-> " << monster.getDropItemName() << " 획득!\n";
			player.addExp(monster.getExpReward());
			inventory.AddItem({ monster.getDropItemName(), monster.getDropItemPrice() }, false);
			return 1;
		}
		std::cout << "\n";
	}
	else {
		useBattleItem(player, inventory);
	}

	std::cout << "--- 몬스터 턴 ---\n";
	int realDamage = monster.getPower() - player.getDefense();
	if (realDamage < 1) {
		realDamage = 1;
	}

	monster.attack(&player);
	int beforeHp = player.getHP();
	player.setHP(player.getHP() - realDamage);
	std::cout << player.getName() << "에게 " << realDamage << " 데미지!\n";
	std::cout << player.getName() << " HP : " << beforeHp << " -> " << player.getHP();

	if (player.getHP() <= 0) {
		std::cout << " (사망)\n";
		std::cout << "게임 오버!\n";
		return 2;
	}

	std::cout << "\n";
	return 0;
}

inline Monster makeMonsterFromData(const MonsterData& data) {
	return Monster(data.name, data.dropItemCode, data.level, data.hp, data.power, data.defense, data.expReward);
}

// STEP 8: 던전은 방을 순서대로 클리어해야 다음 방으로 진행됩니다.
inline int enterDungeon(Player& player, Inventory<Item>& inventory) {
	std::vector<MonsterData> rooms = {
		{"슬라임", 2, 1, 30, 15, 5, 40},
		{"고블린", 4, 2, 50, 25, 10, 80},
		{"오크", 3, 3, 80, 35, 15, 120}
	};

	MonsterData bossData = { "드래곤", 7, 5, 200, 60, 20, 300 };

	std::cout << "[ 던전 1층 ]\n";
	for (int i = 0; i < static_cast<int>(rooms.size()); i++) {
		Monster roomMonster = makeMonsterFromData(rooms[i]);
		std::cout << i + 1 << "번 방: " << roomMonster.getName()
			<< " (HP " << roomMonster.getHp()
			<< ", 공격력 " << roomMonster.getPower() << ")\n";

		while (roomMonster.getHp() > 0 && player.getHP() > 0) {
			int result = battle(player, roomMonster, inventory);
			if (result == 1) {
				std::cout << "-> 클리어!\n\n";
				break;
			}
			if (result == 2) {
				return 2;
			}
		}
	}

	std::cout << "★ 보스방 개방!\n";
	Monster boss = makeMonsterFromData(bossData);
	std::cout << "보스 " << boss.getName() << " 등장! (HP " << boss.getHp()
		<< ", 공격력 " << boss.getPower()
		<< ", 방어력 " << boss.getDefense() << ")\n";

	while (boss.getHp() > 0 && player.getHP() > 0) {
		int result = battle(player, boss, inventory);
		if (result == 1) {
			std::cout << boss.getName() << "을 처치했습니다!\n";
			std::cout << "=== 게임 클리어! ===\n";
			return 1;
		}
		if (result == 2) {
			return 2;
		}
	}

	return 0;
}