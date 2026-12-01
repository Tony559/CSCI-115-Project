#include "Graph.h"

#include <iostream>

void Graph::insert(Node c) {
	adjList.insert({c, {}});
	//if it's already in there it does nothing
}

void Graph::insert(Node c, std::list<Node> li) {
	adjList.insert({c, li});
}

void Graph::insertEdge(Node c, Node toInsert) {
	if(adjList.find(c) == adjList.end()) {
//		std::cout << "Vertice " << c << " does not exist." << std::endl;
		return;
	}

	adjList[c].push_back(toInsert);
}

void Graph::removeEdge(Node c, Node toRemove) {
	if(adjList.find(c) == adjList.end()) {
	//	std::cout << "Vertice " << c << " does not exist." << std::endl;
		return;
	}

	for(auto it = adjList[c].begin(); it != adjList[c].end();) {
		if(*it == toRemove) {
			adjList[c].erase(it);
			return;
		}
	}
}

void Graph::remove(Node c) {
	adjList.erase(c);
}

std::pair<Node, Node> Graph::getEdge(Node c, Node d) const {
	//Get the edge between c and d

	if(adjList.find(c) == adjList.end()) {
		//std::cout << "Vertice " << c << " does not exist." << std::endl;
		return {{0,0},{0,0}};
	}
	//c doesn't exist return 0 0

	for(const auto& q : adjList.at(c)) {
		if(q == d) return {c, d};
	}
//	std::cout << "No edge exists between, " << c << " and " << d << std::endl;
	return {{0,0}, {0,0}};	
}

std::list<Node> Graph::getAdjacentVert(Node c) const {
	if(adjList.find(c) == adjList.end()) return {};
	return adjList.at(c);

}

//dont use pelease
/*
void Graph::display() const {
	for(auto pair : adjList) {
		std::cout << pair.first << " is connected to:\n";
		for(auto c : pair.second) {
			std::cout << "\t" << c << std::endl;
		}
	}
}
*/
