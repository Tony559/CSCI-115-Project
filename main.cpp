#include <iostream>
#include <string>
#include <vector> 

#include "Utilities.h"
#include "Character.h"
#include "MatrixAndMap.h"
#include "Graph.h"

using namespace std;









int main() {

    string menuInput;
    vector<string> mapNames = {"map1.txt", "map2.txt", "map3.txt"};
    int currMap = 0;
    do {
        menuLoop();
        menuInput = getMenuChoice();
        if (menuInput == "1") {
            startGame(mapNames, currMap);
        } else if (menuInput == "2") {
            mapNames.push_back(importMap());
        } else if (menuInput == "3") {
            currMap = selectMap(mapNames);
        } else if (menuInput == "4") { //menuInput == "4"
            viewRules();
        } 
    } while (menuInput != "5");

	cout << "after 5\n";

	Map m("map1.txt");
	Graph g;
	g.constructGraphFromMatrix(m.weightedMap);
	g.display();

    
    // Map m("map1.txt");
    // cout << endl;
    // Map m1("map2.txt");
	// cout << endl;
    // Map m2("map3.txt");
}


