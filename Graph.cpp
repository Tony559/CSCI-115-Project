#include "graph.h"

#include <iostream>

void Graph::insert(char c) {
	adjList.insert({c, {}});
	//if it's already in there it does nothing
}

void Graph::insert(char c, std::list<char> li) {
	adjList.insert({c, li});
}

void Graph::insertEdge(char c, char toInsert) {
	if(adjList.find(c) == adjList.end()) {
		std::cout << "Vertice " << c << " does not exist." << std::endl;
		return;
	}

	adjList[c].push_back(toInsert);
}

void Graph::removeEdge(char c, char toRemove) {
	if(adjList.find(c) == adjList.end()) {
		std::cout << "Vertice " << c << " does not exist." << std::endl;
		return;
	}

	for(auto it = adjList[c].begin(); it != adjList[c].end();) {
		if(*it == toRemove) {
			adjList[c].erase(it);
			return;
		}
	}
}

void Graph::remove(char c) {
	adjList.erase(c);
}

std::pair<char, char> Graph::getEdge(char c, char d) const {
	//Get the edge between c and d

	if(adjList.find(c) == adjList.end()) {
		std::cout << "Vertice " << c << " does not exist." << std::endl;
		return {0,0};
	}
	//c doesn't exist return 0 0

	for(const char& q : adjList.at(c)) {
		if(q == d) return {c, d};
	}
	std::cout << "No edge exists between, " << c << " and " << d << std::endl;
	return {0, 0};	
}

std::list<char> Graph::getAdjacentVert(char c) const {
	if(adjList.find(c) == adjList.end()) return {0,0};
	return adjList.at(c);

}

void Graph::display() const {
	for(auto pair : adjList) {
		std::cout << pair.first << " is connected to:\n";
		for(char c : pair.second) {
			std::cout << "\t" << c << std::endl;
		}
	}
}
