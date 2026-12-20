#pragma once

#include <iostream>

template <typename T>
class Queue {
private: 
	int MaxSize, size, head, tail;
	T* arr;
public:
	Queue(int _MaxSize) {
		if (_MaxSize <= 0) throw "Размер должен быть положительным";
		MaxSize = _MaxSize;
		arr = new T[MaxSize];
		size = head = 0;
		tail = -1;
	}

	Queue(const Queue& q) {
		MaxSize = q.MaxSize;
		arr = new T[MaxSize];
		size = q.size;
		head = q.head;
		tail = q.tail;
		for (int i = 0; i < size; i++) {
			int idx = (head + i) % MaxSize;
			arr[idx] = q.arr[idx];
		}
	}

	~Queue() {
		delete[] arr;
	}

	Queue& operator=(const Queue& q) {
		if (this!=&q) {
			if (MaxSize != q.MaxSize) {
				delete[] arr;
				MaxSize = q.MaxSize;
				arr = new T[MaxSize];
			}
			head = q.head;
			tail = q.tail;
			size = q.size;
			for (int i = 0; i < size; i++) {
				int idx = (head + i) % MaxSize;
				arr[idx] = q.arr[idx];
			}
		}
		return *this;
	}
	
	bool operator==(const Queue& q) const {
		if (MaxSize != q.MaxSize) return 0;
		if (size != q.size) return 0;
		for (int i = 0; i < size; i++) {
			int th = (head + i) % MaxSize;
			int inq = (q.head + i) % q.MaxSize;
			if (arr[th] != q.arr[inq]) return 0;
		}
		return 1;
	}

	bool operator !=(const Queue & q) const{
		return !(*this == q);
	}

	bool IsEmpty() const { return !size; }
	bool IsFull() const { return size == MaxSize; }

	void push(const T& el) {
		if (IsFull()) throw "Очередь заполнена";
		if (tail == MaxSize - 1) tail = -1;
		tail++;
		arr[tail] = el;
		size++;
	}

	T pop() {
		if (IsEmpty()) throw "Очередь пуста";
		T res = arr[head];
		if (head == MaxSize - 1) head = -1;
		head++;
		size--;
		return res;
	}

	T top_front() const {
		if (IsEmpty()) throw "Очередь пуста";
		return arr[head];
	}

	T top_back() const {
		if (IsEmpty()) throw "Очередь пуста";
		return arr[tail];
	}

	void Clr() {
		head = size = 0;
		tail = -1;
	}
};