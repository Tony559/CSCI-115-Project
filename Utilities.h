
#ifndef UTILITIES_H
#define UTILITIES_H

#include <vector>
#include <string>


class Node {
    private:
        
    
    public:
        int index;
        int dist;
        int weightMonkey;
        int weightBird;
        int weightFish;
        int weightFrog;
        char ch;
        Node(int i, int d);
        Node(int wm, int wb, int wfi, int wfr, char c);
        Node();
};
class PriorityQueue {
    private:
        Node* queue;
        int* table;
        int size;
        int capacity;

        void heapifyUp(int index);
        void heapifyDown(int i, int size);
    public:
        PriorityQueue(int c);
        PriorityQueue();
        ~PriorityQueue();

        void enqueue(int index, int dist);
        Node dequeue();

        bool isEmpty() const;
        int getSize() const;

        void decreaseKey(int index, int value);
        int getParent(int child);

        bool contains(int index) const;
};

void clrscr();
void menuLoop();
int verifyCharInput(std::string input);
void moveCharacter(int character);
std::string getMenuChoice();


void startGame(std::vector<std::string> mapNames, int currMap);
std::string importMap();
int selectMap(std::vector<std::string> mapNames);
void viewRules();

#endif
