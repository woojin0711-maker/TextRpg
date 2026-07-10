#pragma once
#include <algorithm>
#include <iostream>
#include "Item.h"

// STEP 5/6: 동적 배열을 직접 관리하는 템플릿 인벤토리입니다.
// T는 name, price 멤버를 가진 타입이라고 가정합니다.
template<typename T>
class Inventory {
private:
	T* pItems_;
	int capacity_;
	int size_;

public:
	Inventory(int capacity = 10)
		: capacity_(capacity), size_(0) {
		pItems_ = new T[capacity_];
	}

	// 깊은 복사: 다른 인벤토리와 배열 메모리를 공유하지 않습니다.
	Inventory(const Inventory& other)
		: capacity_(other.capacity_), size_(other.size_) {
		pItems_ = new T[capacity_];
		for (int i = 0; i < size_; i++) {
			pItems_[i] = other.pItems_[i];
		}
	}

	Inventory& operator=(const Inventory& other) {
		if (this == &other) {
			return *this;
		}

		delete[] pItems_;
		capacity_ = other.capacity_;
		size_ = other.size_;
		pItems_ = new T[capacity_];
		for (int i = 0; i < size_; i++) {
			pItems_[i] = other.pItems_[i];
		}
		return *this;
	}

	~Inventory() {
		delete[] pItems_;
	}

	void Resize(int newCapacity) {
		if (newCapacity <= capacity_) {
			return;
		}

		T* pNewItems = new T[newCapacity];
		for (int i = 0; i < size_; i++) {
			pNewItems[i] = pItems_[i];
		}

		delete[] pItems_;
		pItems_ = pNewItems;
		capacity_ = newCapacity;
	}

	void AddItem(const T& item, bool showMessage = true) {
		if (showMessage) {
			std::cout << "아이템 추가 시도... (현재 " << size_ << "/" << capacity_ << ")\n";
		}
		if (size_ >= capacity_) {
			int oldCapacity = capacity_;
			Resize(capacity_ * 2);
			if (showMessage) {
				std::cout << "-> 인벤토리 자동 확장! (" << oldCapacity << " -> " << capacity_ << ")\n";
			}
		}

		pItems_[size_] = item;
		size_++;
		if (showMessage) {
			std::cout << "-> 아이템 추가 완료\n";
		}
	}

	bool RemoveLastItem() {
		if (size_ <= 0) {
			return false;
		}
		size_--;
		return true;
	}

	bool RemoveAt(int index) {
		if (index < 0 || index >= size_) {
			return false;
		}

		for (int i = index; i < size_ - 1; i++) {
			pItems_[i] = pItems_[i + 1];
		}
		size_--;
		return true;
	}

	T* GetItem(int index) {
		if (index < 0 || index >= size_) {
			return nullptr;
		}
		return &pItems_[index];
	}

	const T* GetItem(int index) const {
		if (index < 0 || index >= size_) {
			return nullptr;
		}
		return &pItems_[index];
	}

	int GetSize() const { return size_; }
	int GetCapacity() const { return capacity_; }

	void SortItems() {
		std::sort(pItems_, pItems_ + size_, compareByPrice);
	}

	void PrintAllItems() const {
		std::cout << "[ 가격순 정렬 후 인벤토리 ]\n";
		if (size_ == 0) {
			std::cout << "비어 있습니다.\n";
			return;
		}

		for (int i = 0; i < size_; i++) {
			std::cout << i + 1 << ". " << pItems_[i].name << " (" << pItems_[i].price << "G)\n";
		}
	}
};