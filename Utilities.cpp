#include "Utilities.h"
#include "MatrixAndMap.h"
#include "Character.h"
#include "Graph.h"

#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <sstream>
#include <utility>

Node::Node(int i, int d) { 
    index = i;
    dist = d;  
    ch = '\0'; // fix later
    weightMonkey = -1; // fix later
    weightBird = -1; // fix later
    weightFish = -1; // fix later
    weightFrog = -1; // fix later
    
}
Node::Node(int wm, int wb, int wfi, int wfr, char c) {

    weightMonkey = wm; 
    weightBird = wb; 
    weightFish = wfi; 
    weightFrog = wfr;  
    ch = c;
    index = 0; // fix later
    dist = 0; // fix later
}
Node::Node() {
    index = 0;
    dist = 0;
    ch = '\0'; // fix later
    weightMonkey = -1; // fix later
    weightBird = -1; // fix later
    weightFish = -1; // fix later
    weightFrog = -1; // fix later
    
}

// move a new node upward until parent has a smaller frequency
// move a node upward until parent has a smaller distance
void PriorityQueue::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2; // find parent index

        if (queue[index].dist < queue[parent].dist) { // if child is smaller than parent
            std::swap(queue[index], queue[parent]); // swap them

            table[queue[index].index] = index; // update positions in table after swap
            table[queue[parent].index] = parent;

            index = parent; // move up to parent position
        }
        else {
            return; // node is in correct position
        }
    }
}

// move a node down by swapping with its smallest child
void PriorityQueue::heapifyDown(int i, int size) {
    while (true) {
        int left = 2 * i + 1; // left child index
        int right = 2 * i + 2; // right child index
        int smallest = i;

        if (left < size && queue[left].dist < queue[smallest].dist) {
            smallest = left; // left child is smaller
        }

        if (right < size && queue[right].dist < queue[smallest].dist) {
            smallest = right; // right child is smaller
        }

        if (smallest != i) { // if parent is not the smallest
            std::swap(queue[i], queue[smallest]); // swap parent with smallest child

            table[queue[i].index] = i; // update positions after swap
            table[queue[smallest].index] = smallest;

            i = smallest; // continue checking from new position
        }
        else {
            return; // node is in correct position
        }
    }
}
// allocate heap array and table
PriorityQueue::PriorityQueue(int c) {
    capacity = c;
    size = 0;

    queue = new Node[capacity]; // create array for heap
    table = new int[capacity]; // create array to track positions of nodes

    for (int i = 0; i < capacity; i++) {
        table[i] = -1; // -1 means vertex is not in queue
    }
}
PriorityQueue::PriorityQueue() {
    capacity = 0;
    size = 0;
    queue = nullptr;
    table = nullptr;
}
//destructor
PriorityQueue::~PriorityQueue() {
    delete[] queue;
    delete[] table;
}
// add node to end of heap then move it to correct position
void PriorityQueue::enqueue(int index, int dist) {
    if (size >= capacity) { // check if queue is full
        std::cout << "Queue full" << std::endl;
        return;
    }

    queue[size] = Node(index, dist); // add new node at end
    table[index] = size; // store position of node in table

    heapifyUp(size); // move node upward if needed
    size++;
}
// remove and return node with smallest distance
Node PriorityQueue::dequeue() {
    if (size == 0) {
        return Node(-1, 0); // empty queue
    }

    Node temp = queue[0]; // save smallest node to return

    table[temp.index] = -1; // node is no longer in queue

    size--;

    if (size > 0) {
        queue[0] = queue[size]; // move last node to root
        table[queue[0].index] = 0; // update its position in table

        heapifyDown(0, size); // move root down to correct position
    }

    return temp;
}

bool PriorityQueue::isEmpty() const {
    return size == 0;
}
int PriorityQueue::getSize() const {
    return size;
}
// update distance of a node and fix its position in heap
void PriorityQueue::decreaseKey(int index, int dist) {
    int position = table[index]; // find position of vertex in heap

    if (position == -1) {
        return; // vertex not in queue
    }

    if (dist < queue[position].dist) { // only update if new distance is smaller
        queue[position].dist = dist; // update distance
        heapifyUp(position); // move node upward if needed
    }
}
int PriorityQueue::getParent(int child) { 
    if (child % 2 == 0) { 
        return (child / 2) - 1;
    } 
    else {
        return child / 2;
    }
}
// check if a vertex is currently in the priority queue
bool PriorityQueue::contains(int index) const {
    return index >= 0 && index < capacity && table[index] != -1; // valid index and exists in queue
}




// move along the path one step per input
void moveCharacter(Map& m, Character& character,
                   const std::vector<std::pair<int, int>>& path) {
    if (path.empty()) {
        std::cout << "No path found." << std::endl;
        return;
    }

    // the first coordinate must be the animal's current position
    if (path.front().first != character.posXCurrent ||
        path.front().second != character.posYCurrent) {
        std::cout << "Path does not start at the character."
                  << std::endl;
        return;
    }

    // highlight the path
    for (const auto& coordinate : path) {
        m.setHighlighted(coordinate.first, coordinate.second, true);
    }

    // the starting tile has already been reached
    m.setHighlighted(character.posXCurrent,
                     character.posYCurrent, false);

    std::size_t nextStep = 1;
    bool stopped = false;
    std::string message;
    std::string input;

    clrscr();
    m.printColoredMap();

    while (nextStep < path.size() && !stopped) {
        std::cout << "Space then Enter: move one tile | "
                     "Q then Enter: stop" << std::endl;

        // do not use std::ws because the space is our movement input
        if (!std::getline(std::cin, input)) {
            stopped = true;
            message = "Input closed.";
        }
        else if (input == "q" || input == "Q") {
            stopped = true;
            message = "Movement stopped.";
        }
        else if (input == " ") {
            int row = path[nextStep].first;
            int col = path[nextStep].second;

            if (m.moveCharacter(character, row, col)) {
                nextStep++;
            }
            else {
                stopped = true;
                message = "Movement stopped: the next tile is blocked "
                          "or the path is invalid.";
            }

            clrscr();
            m.printColoredMap();
        }
        else {
            std::cout << "Invalid input. Enter one space to move, "
                         "or Q to stop." << std::endl;
        }
    }

    // clear the remaining path when finished or stopped
    for (const auto& coordinate : path) {
        m.setHighlighted(coordinate.first, coordinate.second, false);
    }

    clrscr();
    m.printColoredMap();

    if (nextStep == path.size()) {
        std::cout << "Destination reached." << std::endl;
    }
    else {
        std::cout << message << std::endl;
    }
}

void clrscr() {
    std::cout << "\033[2J\033[1;1H";
}
void menuLoop() {
    clrscr();
    std::cout << "=-------------------------=" << std::endl;
    std::cout << "=------- MAIN MENU -------=" << std::endl;
    std::cout << "=-------------------------=" << std::endl;
    std::cout << "=      1. Start Game      =" << std::endl;
    std::cout << "=      2. Import Map      =" << std::endl;
    std::cout << "=      3. Select Map      =" << std::endl;
    std::cout << "=      4. View Rules      =" << std::endl;
    std::cout << "=-------------------------=" << std::endl;
    std::cout << "=      5.   Quit          =" << std::endl;
    std::cout << "=-------------------------=" << std::endl;
    std::cout << std::endl;
    std::cout << "Input: ";
}
std::string getMenuChoice() {
    std::string choice;
    std::getline(std::cin >> std::ws, choice);
    
    //validation
    if (choice == "1" || choice == "2" || choice == "3" || choice == "4" || choice == "5") {
        return choice;
    }
    else {
        std::cout << "Invalid Menu Selection" << std::endl << "Accepted values: \"1\", \"2\", \"3\", \"4\", \"5\"";
        std::cout << "Please Try Again.";
        return "Invalid";
    }
}

void startGame(std::vector<std::string> mapNames, int currMap) {
    // confirmation of game start and map
    clrscr();
    std::string mapName = mapNames.at(currMap);
    Map m(mapName);
    m.printColoredMap();
    std::string input = "";
    std::cout << "Continue with current map and start game? Y/N"
              << std::endl;

    while (input != "Y" && input != "y") {
        std::getline(std::cin >> std::ws, input);

        if (input == "N" || input == "n") {
            return;
        }
        else if (input != "Y" && input != "y") {
            std::cout << "Invalid selection. Enter Y or N:"
                    << std::endl;
        }
    }
    clrscr();

    // place characters randomly
        // validate start positions
    Character monkey;
    Character bird;
    Character fish;
    Character frog;

    m.placeCharacter('M', monkey);
    m.placeCharacter('B', bird);
    m.placeCharacter('F', fish);
    m.placeCharacter('G', frog);

    Graph graph;
    graph.constructGraphFromMatrix(m.weightedMap);

    bool playing = true;

    while (playing) {
        clrscr();
        m.printColoredMap();

        // select the animal and destination
        std::string currCharacter = selectCharacter(m);

        if (currCharacter.empty()) {
            return; // input was closed
        }

        std::string destination = selectCoordinate(m);

        if (destination.empty()) {
            return;
        }
        std::istringstream coordinates(destination);
        char opening, comma, closing;
        int rowDest, colDest;
        if (!(coordinates >> opening >> rowDest >> comma >> colDest >> closing)) {
            return;
        }
        // use the actual character object so its current position stays updated
        Character* selected = nullptr;
        if (currCharacter == "Monkey") selected = &monkey;
        else if (currCharacter == "Bird") selected = &bird;
        else if (currCharacter == "Fish") selected = &fish;
        else if (currCharacter == "Frog") selected = &frog;

        if (selected != nullptr) {
            selected->posXDest = rowDest;
            selected->posYDest = colDest;

            // Dijkstra reconstructs the coordinate path from its predecessor table
            std::vector<std::pair<int, int>> pi = graph.dijkstra(*selected, rowDest, colDest, m);

            moveCharacter(m, *selected, pi);
        }
        // movement finished, was stopped, or no path was found
        bool validChoice = false;

        while (!validChoice) {
            std::cout << "Select another character? Y to continue, "
                         "Q to return to the main menu: ";

            std::string choice;

            if (!std::getline(std::cin >> std::ws, choice)) {
                return;
            }

            if (choice == "Y" || choice == "y") {
                validChoice = true;
            }
            else if (choice == "Q" || choice == "q") {
                validChoice = true;
                playing = false;
            }
            else {
                std::cout << "Invalid input: Enter Y or Q."
                          << std::endl;
            }
        }
    }
}















   // select character
        // validate character selection

    
    // select coordinate

        // validate coordinate selection

    // use dijkstra to calculate shortest path

        // save path
    

    // pi.push_back(std::make_pair(0, 0));
    // pi.push_back(std::make_pair(0, 1));
    // pi.push_back(std::make_pair(0, 2));
    // pi.push_back(std::make_pair(0, 3));

    // highlight path on map
        // bool variable saved in map, highlighted or not for printing, higher prio over environment, but char has even higher prio
        // function that goes to the nodes on the map and updates the bool variable based on saved path pairs
       
        // highlight each coordinate in the path


        // std::cout << "skibidi: ";
        // std::getline(std::cin >> std::ws, input);




    // loop where space moves the character, update map every time

        // highlighted path will unhighlight once character has gone over it 
        //m.setHighlighted(row, col, false);

        /*
            for (const auto& coordinate : pi) {
                m.setHighlighted(coordinate.first, coordinate.second, false);
            }

        */
        // define input to stop moving character early
        // loop end when at the target location or early quit input is detected

    // loop to select character or end game



std::string selectCharacter(Map m) {
    std::string input;

    while (true) {
        std::cout << "Enter a character name or coordinates (row,col): ";
        if (!std::getline(std::cin >> std::ws, input)) {
            return ""; // stop if input is closed
        }

        // convert input to lowercase
        for (char& letter : input) {
            letter = std::tolower(static_cast<char>(letter));
        }

        if (input == "monkey") {
            return "Monkey";
        }
        else if (input == "bird") {
            return "Bird";
        }
        else if (input == "fish") {
            return "Fish";
        }
        else if (input == "frog") {
            return "Frog";
        }
        else {
            std::istringstream coordinates(input);
            int row, col;
            char opening, comma, closing;

            // check the format: (row,col)
            if (coordinates >> opening >> row >> comma >> col >> closing) {
                coordinates >> std::ws;

                // check punctuation, extra text, and map boundaries
                if (opening == '(' && comma == ',' && closing == ')' &&
                    coordinates.eof() &&
                    row >= 0 && row < 23 && col >= 0 && col < 28) {

                    char character = m.getCurrChar(row, col);

                    if (character == 'M') {
                        return "Monkey";
                    }
                    else if (character == 'B') {
                        return "Bird";
                    }
                    else if (character == 'F') {
                        return "Fish";
                    }
                    else if (character == 'G') {
                        return "Frog";
                    }
                    // terrain characters fall through to invalid input
                }
            }
        }

        std::cout << "Invalid input: Valid inputs are Monkey, Bird, Fish, or Frog" << std::endl;
    }
}

std::string selectCoordinate(Map& m) {
    std::string input;

    while (true) {
        std::cout << "Enter destination coordinates (row,col): ";
        if (!std::getline(std::cin >> std::ws, input)) {
            return ""; // stop if input is closed
        }

        std::istringstream coordinates(input);
        int row, col;
        char opening, comma, closing;

        // check the format: (row,col)
        if (coordinates >> opening >> row >> comma >> col >> closing) {
            coordinates >> std::ws;

            // check punctuation, extra text, and map boundaries
            if (opening == '(' && comma == ',' && closing == ')' &&
                coordinates.eof() &&
                row >= 0 && row < 23 && col >= 0 && col < 28) {

                char character = m.getCurrChar(row, col);

                // destination must not contain an animal
                if (character != 'M' && character != 'B' &&
                    character != 'F' && character != 'G') {

                    return "(" + std::to_string(row) + "," +
                           std::to_string(col) + ")";
                }

                std::cout << "Invalid input: An animal occupies that coordinate."
                          << std::endl;
            }
            else {
                std::cout << "Invalid input: Use (row,col) with rows 0-22 "
                             "and columns 0-27." << std::endl;
            }
        }
        else {
            std::cout << "Invalid input: Enter coordinates in (row,col) format."
                      << std::endl;
        }
    }
}

std::string importMap() {
    clrscr();
    std::string fileName;
    std::cout << "Warning: File must keep same format with borders as map1.txt, map2.txt, map3.txt" << std::endl;
    std::cout << "Enter File Name: ";
    std::getline(std::cin >> std::ws, fileName);
    return fileName;
}

int selectMap(std::vector<std::string> mapNames) {
    //choose between map vector, including imported maps from the user
    std::string input = "";
    int n = 0;
    while (!(input == "y" || input == "Y")) {
        clrscr();
        if (input == "q") { // q to go left
            n--; 
            if (n == -1) { // if n overflows vector to left, set to end of vector
                n = mapNames.size() - 1;
            }
        } 
        else if (input == "e") { // e to go right
            n++;
            if (n == mapNames.size()) { // if n overflows vector to right, set to start of vector
                n = 0;
            }
        }
        

        Map m(mapNames.at(n));
        m.printColoredMap();
        std::cout << "Enter 'y' to select current map" << std::endl
                  << "Enter 'q' to view previous map" << std::endl
                  << "Enter 'e' to view next map" << std::endl;
        std::cout << "Input: ";
        std::getline(std::cin >> std::ws, input);
        
    }
    return n;
    
}

void viewRules() {
    clrscr();
    std::string buffer;
    std::cout << "Select a character by typing their name or coordinate in input area." << std::endl;
    std::cout << std::endl;
    std::cout << "Example: " << std::endl <<
                 " Input: Monkey" << std::endl << 
                 "or" << std::endl <<
                 " Input: (1,1)" << std::endl;
    std::cout << "Monkey represented by M" << std::endl;
    std::cout << " - Monkey cannot occupy ocean or mountain tiles." << std::endl;
    std::cout << "Bird represented by B" << std::endl;
    std::cout << " - Bird cannot occupy desert tiles" << std::endl;
    std::cout << "Fish represented by F" << std::endl;
    std::cout << " - Fish cannot occupy mountain, plain, forest, or desert tiles." << std::endl;
    std::cout << "Frog represented by G" << std::endl;
    std::cout << " - Frog cannot occupy mountain or desert tiles" << std::endl;
    std::cout << std::endl << "Enter any character to continue: " << std::endl;
    std::getline(std::cin >> std::ws, buffer);
}