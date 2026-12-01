#include "Graph.h"

#include <iostream>

void Graph::insert(Node c) {
	adjList.insert({c, {}});
	//if it's already in there it does nothing
}

void Graph::insert(Node c, std::list<std::pair<Node, int>> li) {
	adjList.insert({c, li});
}

void Graph::insert(Node c, Node insertNode, int edgeWeight) {
	Graph::insert(c);
	adjList[c].push_back({insertNode, edgeWeight});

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

//do use pelease

void Graph::display() const {
	for(auto pair : adjList) {
		std::cout << pair.first << "  is connected to:\n";
		for(auto c : pair.second) {
			std::cout << "\n\t" << c.first << std::endl;
			std::cout << "\tedge weight of " << c.second;
		}
		std::cout << std::endl;
	}
}

Terrain charToTerrain(char c) {
    switch (c) {
        case ' ':  return PLAINS;
        case '^':  return HIGH_MOUNTAIN;
        case '\"': return FOREST;
        case '~':  return OCEAN;
        case '.': return DESERT; 
        default:   return PLAINS;
    }
}

void Graph::constructGraphFromMatrix(const Matrix& m) {
    //directional offsets: up, down, left, right
    const int dy[4] = {-1, 1, 0, 0};
    const int dx[4] = {0, 0, -1, 1};

    for (int y = 0; y < m.getRows(); y++) {
        for (int x = 0; x < m.getCols(); x++) {
            Terrain from = charToTerrain(m.at(y, x).ch);

            for (int i = 0; i < 4; i++) {
                int ny = y + dy[i];
                int nx = x + dx[i];

                //bounds check for both rows (y) and columns (x)
                if (ny >= 0 && ny < m.getRows() && nx >= 0 && nx < m.getCols()) {
                    Terrain to = charToTerrain(m.at(ny, nx).ch);
                    this->insert(m.at(y, x), m.at(ny, nx), edgeCost[from][to]);
                }
            }
        }
    }}

// find the cheapest route and return its coordinates from start to destination
std::vector<std::pair<int, int>> Graph::dijkstra(
    Character& currCharacter, int rowDest, int colDest, const Map& map) {

    int startRow = currCharacter.posXCurrent; // X stores the row in this project
    int startCol = currCharacter.posYCurrent; // Y stores the column
    const Matrix& matrix = map.weightedMap;

    // check coordinates before accessing the matrix
    if (startRow < 0 || startRow >= matrix.getRows() ||
        startCol < 0 || startCol >= matrix.getCols() ||
        rowDest < 0 || rowDest >= matrix.getRows() ||
        colDest < 0 || colDest >= matrix.getCols()) {
        return {};
    }

    char animal = matrix.at(startRow, startCol).displayCh;
    int animalNumber = 0;
    if (animal == 'M') animalNumber = 1;
    else if (animal == 'B') animalNumber = 2;
    else if (animal == 'F') animalNumber = 3;
    else if (animal == 'G') animalNumber = 4;

    if (animalNumber == 0) {
        return {};
    }

    // give each graph node an integer ID for the priority queue
    std::vector<Node> vertices;
    std::unordered_map<Node, int, NodeHash> vertexID;
    int source = -1;
    int destination = -1;

    for (const auto& entry : adjList) {
        int id = static_cast<int>(vertices.size());
        vertices.push_back(entry.first);
        vertexID[entry.first] = id;

        if (entry.first.row == startRow && entry.first.col == startCol) {
            source = id;
        }
        if (entry.first.row == rowDest && entry.first.col == colDest) {
            destination = id;
        }
    }

    if (source == -1 || destination == -1) {
        return {};
    }

    int n = static_cast<int>(vertices.size());
    const int infinity = std::numeric_limits<int>::max();
    std::vector<int> d(n, infinity);
    std::vector<int> previous(n, -1); // predecessor IDs, not the finished path
    std::vector<bool> visited(n, false);
    PriorityQueue pq(n);

    d[source] = 0;
    pq.enqueue(source, 0);
    bool reached = false;

    while (!pq.isEmpty() && !reached) {
        int u = pq.dequeue().index;
        visited[u] = true;

        // the destination's distance is final once it leaves the min heap
        if (u == destination) {
            reached = true;
        }
        else {
            for (const auto& edge : adjList.at(vertices[u])) {
                int v = vertexID.at(edge.first);
                int row = vertices[v].row;
                int col = vertices[v].col;
                char display = matrix.at(row, col).displayCh;
                bool occupied = display == 'M' || display == 'B' ||
                                display == 'F' || display == 'G';
                int animalWeight = matrix.getValue(row, col, animalNumber);

                // skip settled vertices, other animals, and forbidden terrain
                if (!visited[v] && !occupied && animalWeight >= 0) {
                    // use the directed terrain transition cost already in the graph
                    int weight = edge.second;

                    if (weight >= 0 && d[u] <= infinity - weight) {
                        int candidate = d[u] + weight;

                        if (candidate < d[v]) {
                            d[v] = candidate;
                            previous[v] = u; // the cheaper route to v comes from u

                            if (pq.contains(v)) {
                                pq.decreaseKey(v, d[v]);
                            }
                            else {
                                pq.enqueue(v, d[v]);
                            }
                        }
                    }
                }
            }
        }
    }

    if (!reached) {
        return {}; // no legal route to the destination
    }

    // follow predecessor links backward from the destination
    std::vector<std::pair<int, int>> path;
    int current = destination;
    while (current != -1) {
        path.push_back({vertices[current].row, vertices[current].col});
        current = previous[current];
    }

    // movement needs the start first and the destination last
    std::reverse(path.begin(), path.end());
    return path;
}