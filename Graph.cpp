#include "Graph.h"

#include <iostream>

void Graph::insert(Node c) {
	adjList.insert({c, {}});
	//if it's already in there it does nothing
}

void Graph::insert(Node c, std::list<std::pair<Node, int>> li) {
	adjList.insert({c, li});
}

void Graph::insertEdge(Node c, std::pair<Node, int> toInsert) {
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
		if(it->first == toRemove) {
			adjList[c].erase(it);
			return;
		}
	}
}

void Graph::remove(Node c) {
	adjList.erase(c);
}

std::pair<Node, int> Graph::getEdge(Node c, Node d) const {
	//Get the edge between c and d

	if(adjList.find(c) == adjList.end()) {
		//std::cout << "Vertice " << c << " does not exist." << std::endl;
		return {{0,0},0};
	}
	//c doesn't exist return 0 0

	for(const auto& q : adjList.at(c)) {
		if(q.first == d) return {q.first, q.second}; //node, int
	}
//	std::cout << "No edge exists between, " << c << " and " << d << std::endl;
	return {{0,0}, 0};	
}

std::list<std::pair<Node, int>> Graph::getAdjacentVert(Node c) const {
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


void Graph::constructGraphFromMatrix(const Matrix& m) {
	//23 col, 28 row our map size
	//rows is y and cols is x

	for(int y = 0; y < m.getRows(); y++) {
		for(int x = 0; x < m.getCols(); x++) {
			int up, down, left, right;
			up = y - 1; down = y + 1;
			right = x + 1; left = x - 1;

			if(up > 0) { //up case, top row
				this->insertEdge(m[y][x], m[up][x]);
			}
			if(down < m.getRows() - 1) { //down case, bottom row
				this->insertEdge(m[y][x], m[down][x]);
			}			
			if(left > 0) { // left side
				this->insertEdge(m[y][x], m[y][left]);
			}
			if(right < m.getRows() - 1) { //right side
				this->insertEdge(m[y][x], m[y][right]);
			}
		}
	}


