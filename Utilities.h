
#ifndef UTILITIES_H
#define UTILITIES_H

#include <vector>
#include <string>
#include <utility>
#include <iostream>

class Map;
class Character;

class Node {
    private:
        
    
    public:
		int row, col;
        int index;
        int dist;
        int weightMonkey;
        int weightBird;
        int weightFish;
        int weightFrog;
        char displayCh;
        char ch;
        bool highlighted = false;

        Node(int i, int d);
        Node(int wm, int wb, int wfi, int wfr, char c);
        Node();

		bool operator==(const Node& other) const {
			return row == other.row && col == other.col && ch == other.ch;
		}

		friend std::ostream& operator<<(std::ostream& os, const Node& other) {
			os << "Char: " << other.ch << " | row, col " << other.row << " " << other.col;
			return os;
		}
};
struct NodeHash {
	std::size_t operator()(const Node& other) const {
	//TODO change me in the future when index is changed to row col
		std::size_t hash1 = std::hash<int>{}(other.row);
		std::size_t hash2 = std::hash<char>{}(other.ch);

		return hash1 ^ (hash2 << 1);
	}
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
void moveCharacter(Map& m, Character& character,
                   const std::vector<std::pair<int, int>>& path);
std::string getMenuChoice();


void startGame(std::vector<std::string> mapNames, int currMap);
    std::string selectCharacter(Map m);
    std::string selectCoordinate(Map& m);

std::string importMap();
int selectMap(std::vector<std::string> mapNames);
void viewRules();

#endif
