#include <iostream>
#include <string>
#include <limits>

#include "System.h"
#include "Inventory.h"
#include "Monster.h"
#include "Player.h"
#include "Warrior.h"
#include "Magician.h"
#include "Thief.h"
#include "Archer.h"
#include "AlchemyWorkshop.h"
#include "ConsoleHelper.h"

using namespace std;

int HPPotion = 0;
int MPPotion = 0;
bool isGameStart = false;
const int SIZE = 4;
int stats[SIZE] = { 0 };
string name;

// 포인터로 HP 포션과 MP 포션의 실제 변수 값을 한 번에 바꿉니다.
void setPotion(int count, int* p_HPPotion, int* p_MPPotion) {
	*p_HPPotion = count;
	*p_MPPotion = count;
}

// 메뉴 선택처럼 정해진 숫자 범위 안에서만 입력을 받는 함수입니다.
// 문자를 입력하면 cin 상태를 복구하고 다시 입력받습니다.
int playerChoice(int countFirst, int countLast) {
	int choice = -1;

	while (choice < countFirst || choice > countLast) {
		if (!(cin >> choice)) {
			cout << "숫자만 입력해주세요.\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			choice = -1;
			continue;
		}

		if (choice < countFirst || choice > countLast) {
			cout << countFirst << "부터 " << countLast << "까지 입력해주세요.\n";
		}
	}

	return choice;
}

// 캐릭터 생성 단계에서 사용하는 임시 스탯 출력 함수입니다.
int status() {
	cout << "====================================\n";
	cout << name << "의 상태\n";
	cout << "====================================\n";
	cout << "HP : " << stats[0] << "       MP : " << stats[1] << "\n";
	cout << "공격력 : " << stats[2] << "    방어력 : " << stats[3] << "\n";
	cout << "====================================\n";
	return 0;
}

int main() {
	cout << R"(===========================================
[Dungeon Escape Text RPG]
============================================
이름을 입력하세요 : )";

	cin >> name;

	// 기본 HP/MP를 입력받습니다. 너무 낮은 값은 다시 입력하게 합니다.
	cout << "HP와 MP를 입력하세요 : ";
	while (true) {
		if (!(cin >> stats[0] >> stats[1])) {
			cout << "숫자만 입력해주세요. : ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}

		if (stats[0] <= 50 || stats[1] <= 50) {
			cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요. : ";
		}
		else {
			break;
		}
	}

	// 기본 공격력/방어력을 입력받습니다.
	cout << "공격력과 방어력을 입력하세요 : ";
	while (true) {
		if (!(cin >> stats[2] >> stats[3])) {
			cout << "숫자만 입력해주세요. : ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}

		if (stats[2] <= 50 || stats[3] <= 50) {
			cout << "공격력이나 방어력이 너무 작습니다. 다시 입력해주세요. : ";
		}
		else {
			break;
		}
	}
	status();

	setPotion(5, &HPPotion, &MPPotion);

	cout << R"(* HP 포션 5개, MP 포션 5개가 기본 지급되었습니다.
============================================
< 캐릭터 강화 >
1. HP UP    2. MP UP    3. 공격력 2배
4. 방어력 2배  5. 현재 능력치  0. 게임 시작
============================================
번호를 선택해주세요: )";

	// 게임 시작 전, 지급된 포션으로 능력치를 강화하는 구간입니다.
	while (!isGameStart) {
		cout << "번호를 선택해주세요: ";

		switch (playerChoice(0, 5)) {
		case 0:
			cout << "게임을 시작합니다!\n";
			isGameStart = true;
			break;
		case 1:
			if (HPPotion <= 0) {
				cout << "HP 포션이 없습니다.\n";
				break;
			}
			stats[0] += 20;
			HPPotion--;
			cout << "HP가 20 증가했습니다. (HP 포션 차감: 남은 포션 " << HPPotion << "개)\n";
			break;
		case 2:
			if (MPPotion <= 0) {
				cout << "MP 포션이 없습니다.\n";
				break;
			}
			stats[1] += 20;
			MPPotion--;
			cout << "MP가 20 증가했습니다. (MP 포션 차감: 남은 포션 " << MPPotion << "개)\n";
			break;
		case 3:
			stats[2] *= 2;
			cout << "공격력이 2배 증가했습니다.\n";
			break;
		case 4:
			stats[3] *= 2;
			cout << "방어력이 2배 증가했습니다.\n";
			break;
		case 5:
			status();
			break;
		}
	}

	Player* player = nullptr;
	Inventory<Item> inventory;

	// 강화에 쓰고 남은 포션을 실제 인벤토리에 넣어 전투 중 사용할 수 있게 합니다.
	for (int i = 0; i < HPPotion; i++) {
		inventory.AddItem(items[0], false);
	}
	for (int i = 0; i < MPPotion; i++) {
		inventory.AddItem(items[1], false);
	}

	// 선택한 직업에 따라 서로 다른 Player 자식 객체를 생성합니다.
	cout << "< 전직 시스템 >\n";
	cout << name << "님, 직업을 선택해주세요!\n";
	cout << "1. 전사  2. 마법사  3. 도적  4. 궁수\n";
	cout << "선택: ";

	switch (playerChoice(1, 4)) {
	case 1:
		cout << "전사를 선택했습니다.\n";
		player = new Warrior(name, 1, stats[0], stats[1], stats[2], stats[3]);
		break;
	case 2:
		cout << "마법사를 선택했습니다.\n";
		player = new Magician(name, 1, stats[0], stats[1], stats[2], stats[3]);
		break;
	case 3:
		cout << "도적을 선택했습니다.\n";
		player = new Thief(name, 1, stats[0], stats[1], stats[2], stats[3]);
		break;
	case 4:
		cout << "궁수를 선택했습니다.\n";
		player = new Archer(name, 1, stats[0], stats[1], stats[2], stats[3]);
		break;
	}

	// 메인 메뉴 루프입니다. 던전 클리어 또는 게임 오버 시 루프가 종료됩니다.
	while (isGameStart) {
		clearConsole();
		cout << R"(=== 메인 메뉴 ===
1. 던전 입장
2. 인벤토리 확인
3. 포션 제작소
4. 상태 확인
0. 게임 종료)" << endl;
		cout << "선택 : ";

		switch (playerChoice(0, 4)) {
		case 0:
			isGameStart = false;
			break;
		case 1: {
			int dungeonResult = enterDungeon(*player, inventory);
			if (dungeonResult == 1 || dungeonResult == 2) {
				isGameStart = false;
			}
			waitForEnter();
			break;
		}
		case 2:
			inventory.SortItems();
			inventory.PrintAllItems();
			waitForEnter();
			break;
		case 3:
			openAlchemyWorkshop();
			break;
		case 4:
			player->printPlayerStatus();
			waitForEnter();
			break;
		}
	}

	delete player;
	return 0;
}