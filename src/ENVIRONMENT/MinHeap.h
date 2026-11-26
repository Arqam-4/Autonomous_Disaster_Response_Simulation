#pragma once

class MinHeap {
private:
	int* keys;
	int* nodes;
	int size;
	int capacity;

	bool isLess(int i, int j) const;
	void swapItems(int i, int j);
	void siftUp(int i);
	void siftDown(int i);

public:
	MinHeap();
	~MinHeap();

	void moveDown(int i);
	bool init(int cap);
	void clear();
	bool push(int key, int node);
	bool pop(int& key, int& node);
	bool isEmpty() const;
	int getSize() const;
};