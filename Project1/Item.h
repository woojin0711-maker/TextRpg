#pragma once
#include <iostream>
#include <string>
#include <vector>

// 게임에서 사용하는 아이템의 기본 정보입니다.
// Monster의 dropItemCode는 이 배열의 인덱스를 가리킵니다.
struct Item {
	std::string name;
	int price = 0;
};

// 아이템 코드표입니다.
inline const Item items[] = {
	{"HP 포션", 50},
	{"MP 포션", 50},
	{"슬라임의 끈적한 젤리", 30},
	{"낡은 뼈", 35},
	{"녹슨 검 조각", 45},
	{"미믹의 금화", 80},
	{"어둠의 파편", 120},
	{"불꽃 결정", 150},
	{"수호자의 돌조각", 180}
};

inline bool compareByPrice(const Item& a, const Item& b) {
	return a.price < b.price;
}