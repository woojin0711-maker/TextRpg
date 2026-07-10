#pragma once
#include <cstdlib>
#include <iostream>
#include <limits>

// Windows 콘솔 화면을 지워서 이전 cout 출력이 계속 쌓이지 않게 합니다.
inline void clearConsole() {
	std::system("cls");
}

// 결과를 읽을 시간을 준 뒤, 사용자가 Enter를 누르면 다음 화면으로 넘어갑니다.
inline void waitForEnter() {
	std::cout << "\n계속하려면 Enter를 누르세요...";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::cin.get();
}