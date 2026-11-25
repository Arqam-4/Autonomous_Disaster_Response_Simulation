#include "MinHeap.h"

MinHeap::MinHeap() {
	keys = 0;
	nodes = 0;
	size = 0;
	capacity = 0;
}

MinHeap::~MinHeap() {
	delete[] keys;
	delete[] nodes;
}

// allocates room for cap entries
bool MinHeap::init(int cap) {
	delete[] keys;
	delete[] nodes;
	capacity = cap > 0 ? cap : 1;
	keys = new int[capacity];
	nodes = new int[capacity];
	size = 0;
	return true;
}

void MinHeap::clear() {
	size = 0;
}

bool MinHeap::isEmpty() const { return size == 0; }
int MinHeap::getSize() const { return size; }

bool MinHeap::isLess(int i, int j) const {
	if (keys[i] != keys[j]) return keys[i] < keys[j];
	return nodes[i] < nodes[j];
}

void MinHeap::swapItems(int i, int j) {
	int k = keys[i];  keys[i] = keys[j];   keys[j] = k;
	int n = nodes[i]; nodes[i] = nodes[j]; nodes[j] = n;
}

// moves an element up until its parent is smaller
void MinHeap::siftUp(int i) {
	while (i > 0) {
		int parent = (i - 1) / 2;
		if (!isLess(i, parent)) break;
		swapItems(i, parent);
		i = parent;
	}
}

// moves element down until both children are larger
void MinHeap::moveDown(int i) {
	for (;;) {
		int left = 2 * i + 1;
		int right = left + 1;
		int smallest = i;
		if (left < size && isLess(left, smallest)) smallest = left;
		if (right < size && isLess(right, smallest)) smallest = right;
		if (smallest == i) break;
		swapItems(i, smallest);
		i = smallest;
	}
}

bool MinHeap::push(int key, int node) {
	if (keys == 0 || size >= capacity) return false;
	keys[size] = key;
	nodes[size] = node;
	size++;
	siftUp(size - 1);
	return true;
}

// removes the entry with the smallest key
bool MinHeap::pop(int& key, int& node) {
	if (size == 0)
		return false;
	key = keys[0];
	node = nodes[0];
	size--;
	if (size > 0) {
		keys[0] = keys[size];
		nodes[0] = nodes[size];
		moveDown(0);
	}
	return true;
}
