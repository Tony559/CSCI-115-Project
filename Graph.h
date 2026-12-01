#ifndef GRAPH_H
#define GRAPH_H

#include <list>
#include <vector>
#include <unordered_map>

#include "MatrixAndMap.h"
#include "Utilities.h"

enum Terrain {
    HIGH_MOUNTAIN = 0,
    PLAINS = 1,
    FOREST = 2,
    DESERT = 3,
    OCEAN = 4,
};


const std::vector<std::vector<int>> edgeCost = {
        // HighMtn, Plain, Forest, Desert, Ocean
        {  2,       1,     1,      1,      10 }, // From High Mountain
        {  5,       1,     3,      2,      2  }, // From Plain
        {  6,       2,     3,      2,      5  }, // From Forest
        { 10,       2,     3,      2,      3  }, // From Desert
        { 10,       3,     3,      3,      1  }  // From Ocean
    };

class Graph {

//Directed graph, by nature

public:
//maps vertices to all their connections
std::unordered_map<Node, std::list<std::pair<Node, int>>, NodeHash> adjList;




void insert(Node c); //inserts a vertice
void insert(Node c, std::list<std::pair<Node, int>> edges);
void insert(Node c, Node insertNode, int edgeWeight);

void insertEdge(Node c, std::pair<Node, int> toInsert);

void removeEdge(Node c, Node toRemove);
void remove(Node c); //Removes a verticie

std::pair<Node, int> getEdge(Node c, Node d) const;

std::list<std::pair<Node, int>> getAdjacentVert(Node c) const;

void display() const;

void constructGraphFromMatrix(const Matrix& m);

std::vector<std::pair<int, int>> dijkstra(Character& currCharacter, int rowDest, int colDest, const Map& map);

};



#endif
