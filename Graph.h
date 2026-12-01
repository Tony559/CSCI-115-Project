#ifndef GRAPH_H
#define GRAPH_H

#include <list>
#include <unordered_map>


#include "MatrixAndMap.h"
#include "Utilities.h"


//TODO make graph undirected

class Graph {

//Directed graph, by nature

public:
//maps vertices to all their connections
std::unordered_map<Node, std::list<Node>, NodeHash> adjList;




void insert(Node c); //inserts a vertice
void insert(Node c, std::list<Node> edges);
void insertEdge(Node c, Node toInsert);

void removeEdge(Node c, Node toRemove);
void remove(Node c); //Removes a verticie

std::pair<Node, Node> getEdge(Node c, Node d) const;

std::list<Node> getAdjacentVert(Node c) const;

void display() const;

void constructGraphFromMatrix(const Matrix& m);


};



#endif
