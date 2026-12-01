#ifndef GRAPH_H
#define GRAPH_H

#include <list>
#include <unordered_map>

#include "MatrixAndMap.h"
#include "Utilities.h"


class Graph {

//Directed graph, by nature

public:
//maps vertices to all their connections
std::unordered_map<Node, std::list<std::pair<Node, int>>, NodeHash> adjList;




void insert(Node c); //inserts a vertice
void insert(Node c, std::list<std::pair<Node, int>>edges);
void insertEdge(Node c, std::pair<Node, int> toInsert);

void removeEdge(Node c, Node toRemove);
void remove(Node c); //Removes a verticie

std::pair<Node, int> getEdge(Node c, Node d) const;

std::list<std::pair<Node, int>> getAdjacentVert(Node c) const;

void display() const;

void constructGraphFromMatrix(const Matrix& m);


};



#endif
