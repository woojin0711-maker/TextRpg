#pragma once
#include <string>
#include <vector>

// 포션 하나를 만들 때 필요한 재료 이름과 개수입니다.
struct Ingredient {
	std::string name;
	int count;
};

// 포션 이름과 필요한 재료 목록을 하나로 묶은 레시피입니다.
struct PotionRecipe {
	std::string potionName;
	std::vector<Ingredient> ingredients;
};

// 포션 제작소에서 검색할 레시피 목록입니다.
inline const std::vector<PotionRecipe> potionRecipes = {
	{"HP포션", {{"허브", 1}, {"맑은물", 1}}},
	{"MP포션", {{"마나꽃", 1}, {"맑은물", 1}}},
	{"스태미나포션", {{"허브", 1}, {"베리", 1}}}
};