#pragma once
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include "PotionRecipe.h"
#include "ConsoleHelper.h"

const int MAX_STOCK = 3;

inline std::map<std::string, int> createPotionStock() {
	std::map<std::string, int> stock;
	for (const PotionRecipe& recipe : potionRecipes) {
		stock[recipe.potionName] = MAX_STOCK;
	}
	return stock;
}

// STEP 7: 포션명별 재고를 관리합니다. 레시피가 있으면 기본 재고 3개로 시작합니다.
inline std::map<std::string, int> potionStock_ = createPotionStock();

// 일반 레시피 출력 형식: HP포션: 허브 x1, 맑은물 x1
inline void printRecipe(const PotionRecipe& recipe) {
	std::cout << "-> " << recipe.potionName << ": ";
	for (std::size_t i = 0; i < recipe.ingredients.size(); i++) {
		const Ingredient& ingredient = recipe.ingredients[i];
		std::cout << ingredient.name << " x" << ingredient.count;
		if (i + 1 < recipe.ingredients.size()) {
			std::cout << ", ";
		}
	}
	std::cout << "\n";
}

// 재료 검색 결과 출력 형식: HP포션 (허브 x1, 맑은물 x1)
inline void printRecipeByIngredient(const PotionRecipe& recipe) {
	std::cout << "-> " << recipe.potionName << " (";
	for (std::size_t i = 0; i < recipe.ingredients.size(); i++) {
		const Ingredient& ingredient = recipe.ingredients[i];
		std::cout << ingredient.name << " x" << ingredient.count;
		if (i + 1 < recipe.ingredients.size()) {
			std::cout << ", ";
		}
	}
	std::cout << ")\n";
}

// 제작소 메뉴 전용 입력 함수입니다. 범위 밖 숫자와 문자 입력을 다시 받습니다.
inline int workshopChoice(int countFirst, int countLast) {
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

inline void showAllPotionRecipes() {
	for (const PotionRecipe& recipe : potionRecipes) {
		printRecipe(recipe);
	}
}

inline void searchPotionByName() {
	std::string searchName;
	bool found = false;
	std::cout << "검색할 포션 이름: ";
	std::cin >> searchName;

	for (const PotionRecipe& recipe : potionRecipes) {
		if (recipe.potionName == searchName) {
			printRecipe(recipe);
			found = true;
		}
	}

	if (!found) {
		std::cout << "해당 포션 레시피를 찾지 못했습니다.\n";
	}
}

inline void searchPotionByIngredient() {
	std::string searchIngredient;
	int foundCount = 0;
	std::cout << "검색할 재료: ";
	std::cin >> searchIngredient;

	for (const PotionRecipe& recipe : potionRecipes) {
		for (const Ingredient& ingredient : recipe.ingredients) {
			if (ingredient.name == searchIngredient) {
				printRecipeByIngredient(recipe);
				foundCount++;
				break;
			}
		}
	}
	std::cout << "총 " << foundCount << "개의 레시피를 찾았습니다.\n";
}

inline int GetStock(const std::string& name) {
	if (potionStock_.find(name) == potionStock_.end()) {
		return 0;
	}
	return potionStock_[name];
}

inline bool DispensePotion(const std::string& name) {
	if (potionStock_.find(name) == potionStock_.end()) {
		std::cout << "-> " << name << " 지급 실패: 알 수 없는 포션입니다!\n";
		return false;
	}

	if (potionStock_[name] <= 0) {
		std::cout << "-> " << name << " 지급 실패: 재고 없음!\n";
		return false;
	}

	potionStock_[name]--;
	std::cout << "-> " << name << " 지급  (재고: " << potionStock_[name] << ")\n";
	return true;
}

inline void ReturnPotion(const std::string& name) {
	if (potionStock_.find(name) == potionStock_.end()) {
		potionStock_[name] = 0;
	}

	if (potionStock_[name] >= MAX_STOCK) {
		std::cout << "-> 공병 반환 실패: " << name << " 재고가 이미 가득 찼습니다.\n";
		return;
	}

	potionStock_[name]++;
	std::cout << "-> 공병 반환    (재고: " << potionStock_[name] << ")\n";
}

inline void showPotionStock() {
	for (const auto& stock : potionStock_) {
		std::cout << stock.first << " 재고: " << stock.second << "\n";
	}
}

inline void openAlchemyWorkshop() {
	while (true) {
		clearConsole();
		std::cout << R"(=== 포션 제작소 ===
1. 전체 레시피 보기
2. 포션 이름으로 검색
3. 재료로 검색
4. 포션 재고 보기
5. 포션 지급
6. 공병 반환
0. 돌아가기

선택: )";

		switch (workshopChoice(0, 6)) {
		case 0:
			return;
		case 1:
			showAllPotionRecipes();
			waitForEnter();
			break;
		case 2:
			searchPotionByName();
			waitForEnter();
			break;
		case 3:
			searchPotionByIngredient();
			waitForEnter();
			break;
		case 4:
			showPotionStock();
			waitForEnter();
			break;
		case 5: {
			std::string name;
			std::cout << "지급할 포션 이름: ";
			std::cin >> name;
			DispensePotion(name);
			waitForEnter();
			break;
		}
		case 6: {
			std::string name;
			std::cout << "반환할 포션 이름: ";
			std::cin >> name;
			ReturnPotion(name);
			waitForEnter();
			break;
		}
		}
	}
}