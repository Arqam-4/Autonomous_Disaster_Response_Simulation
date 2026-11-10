#include"File_I/InputData.h"

#include<iostream>
using namespace std;

// TO DO
// delete the dummy data classes
// as a parameter take the DATA object and access the DSt by . on it
// modify your functions parameters
// try coding your .cpp in a folder and make a .h file for it
// use AI for patterns, jo pta he kese ho ga us ko code krne se acha AI se krwa lo


class location{
    int id;
    char name[50];
char type[20];
public:
  location(){
    id = 0;
    name = "";
    type="";
  }
};

class connection{
   public:
   
    int id;
    int a;
    int b;
    int cost;
    bool blocked;

    connection(){
        id = 0;
        a = 0;
        b=0;
        cost=0;
        blocked=false;
    }

};

class AdjNode{
    public:
    int neighbourid;
    int conid;
    AdjNode* next;

    AdjNode(){
        neighbourid = neighbourid;
        conid = conid;
        next = nullptr;
    }
};

class Environment{
location* loc;
connection* con;
AdjNode** adj;
int maxloc;
int maxxcon;

public:

// Dynamic allocation of classes 
Environment(){
        maxLoc = locCount + 1;       
        locations = new location[maxLoc];
        connections = new connection[maxConn];
        adj = new AdjNode*[maxLoc];
        for (int i = 0; i < maxLoc; i++) 
        adj[i] = nullptr;
    }

     ~Environment() {
        for (int i = 0; i < maxLoc; i++) {
            AdjNode* cur = adj[i];
            while (cur != nullptr) {
                AdjNode* nextNode = cur->next;
                delete cur;
                cur = nextNode;
            }
        }
        delete[] adj;
        delete[] locations;
        delete[] connections;
    }

    //check location exists or not by id

     bool hasLocation(int id) {
        if (id < 1 || id >= maxLoc) 
        return false;
        return locations[id].id == id;
    }

    //copy text used in addlocation

    void copy(char* dest, char* soutce, int ms){
        int i = 0;
        while(source[i]!='\0' && i<ms-1){
            dest[i] = source[i];
            i++;
        }
        dest[i]='\0';

    }

// Add locations by id

     bool addLocation(int id, const char* name, const char* type) {
    if (id < 1 || id >= maxLoc)
     return false;
    if (hasLocation(id))
     return false;
    locations[id].id = id;
    copy(locations[id].name, name, 50);   
    copy(locations[id].type, type, 20);   
    return true;
}

 bool addConnection(int id, int a, int b, int cost, bool blocked) {
        if (id < 1 || id >= maxCon) 
        return false;
        if (!hasLocation(a) || !hasLocation(b))
         return false;
        if (cost <= 0)
         return false;

        connections[id].id = id;
        connections[id].a = a;
        connections[id].b = b;
        connections[id].cost = cost;
        connections[id].blocked = blocked;

        AdjNode* n1 = new AdjNode(b, id);
        n1->next = adj[a];
        adj[a] = n1;

        AdjNode* n2 = new AdjNode(a, id);
        n2->next = adj[b];
        adj[b] = n2;

        return true;
    }