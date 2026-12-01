#ifndef GRAPH_H
#define GRAPH_H

#include <list>
#include <unordered_map>

//TODO make graph undirected

class Graph {

//Directed graph, by nature

public:
//maps vertices to all their connections
std::unordered_map<char, std::list<char>> adjList;




void insert(char c); //inserts a vertice
void insert(char c, std::list<char> edges);
void insertEdge(char c, char toInsert);

void removeEdge(char c, char toRemove);
void remove(char c); //Removes a verticie

std::pair<char, char> getEdge(char c, char d) const;

std::list<char> getAdjacentVert(char c) const;

void display() const;


};



#endif
