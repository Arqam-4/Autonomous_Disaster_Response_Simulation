#include"ConnectionList_I.h"

using namespace std;


// list enqueue
void ConnectionList::addNeighbour(int Nid, int Cid, float cost) {

	ConnectionBlock* newBlock = new ConnectionBlock(Nid, Cid, cost);
	newBlock->next = CL_head;
	CL_head = newBlock;
	neighbourCount++;

}

int ConnectionList::getNeignbourCount() {
	return neighbourCount;
}