#include "Utilities.h"
#include "MatrixAndMap.h"
#include "Character.h"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <fstream>
#include <random>

#define ESC "\033["
#define RESET "\033[0m"

#define PLAINSBG "48;5;41"
#define MOUNTAINBG "48;5;243"
#define WATERBG "48;5;18"
#define FORESTBG "48;5;22"
#define DESERTBG "48;5;222"

#define FORESTTEXT "38;5;41"
#define MOUNTAINTEXT "38;5;249"
#define WATERTEXT "38;5;69"
#define DESERTTEXT "38;5;221"


#define ANIMALLIGHT "1;4;38;2;255;255;255"
//define animal colors


Matrix::Matrix() { 
    rows = 10;
    cols = 10;

    data = new Node*[rows];

    for (int i = 0; i < rows; i++) { 
        data[i] = new Node[cols]();
    }
}
// allocate the matrix rows and columns
Matrix::Matrix(int r, int c) {
    rows = r;
    cols = c;

    data = new Node*[rows]; // array of pointers for each row

    for (int i = 0; i < rows; i++) {
        data[i] = new Node[cols]();  // create each row with values set to 0
    }
}

// set an element at the given row and column
void Matrix::setWeight(int row, int col, int weight, char c, int animal) {
    if (animal == 1) {
        data[row][col].weightMonkey = weight;
		data[row][col].row = row;
		data[row][col].col = col;
    }
    else if (animal == 2) { 
        data[row][col].weightBird = weight;	
		data[row][col].row = row;
		data[row][col].col = col;

    }
    else if (animal == 3) { 
        data[row][col].weightFish = weight;
		data[row][col].row = row;
		data[row][col].col = col;

    }
    else if (animal == 4) { 
        data[row][col].weightFrog = weight;	
		data[row][col].row = row;
		data[row][col].col = col;

    } 
    else {
        return;
    } 
    
}
void Matrix::setMountain(int row, int col, char c) {
    setWeight(row, col, -1, c, 1);        //Monkey
    setWeight(row, col, 1, c, 2);        //Bird
    setWeight(row, col, -1, c, 3);        //Fish
    setWeight(row, col, -1, c, 4);        //Frog
    data[row][col].ch = c;
    data[row][col].displayCh = c;
}
void Matrix::setForest(int row, int col, char c) {
    setWeight(row, col, 1, c, 1);        //Monkey
    setWeight(row, col, 1, c, 2);        //Bird
    setWeight(row, col, -1, c, 3);        //Fish
    setWeight(row, col, 2, c, 4);        //Frog
    data[row][col].ch = c;
    data[row][col].displayCh = c;
}
void Matrix::setPlain(int row, int col, char c) {
    setWeight(row, col, 1, c, 1);        //Monkey
    setWeight(row, col, 1, c, 2);        //Bird
    setWeight(row, col, -1, c, 3);        //Fish
    setWeight(row, col, 3, c, 4);        //Frog
    data[row][col].ch = c;
    data[row][col].displayCh = c;
}
void Matrix::setDesert(int row, int col, char c) {
    setWeight(row, col, 3, c, 1);        //Monkey
    setWeight(row, col, -1, c, 2);        //Bird
    setWeight(row, col, -1, c, 3);        //Fish
    setWeight(row, col, -1, c, 4);        //Frog
    data[row][col].ch = c;
    data[row][col].displayCh = c;
}
void Matrix::setOcean(int row, int col, char c) {
    setWeight(row, col, -1, c, 1);        //Monkey
    setWeight(row, col, 1, c, 2);        //Bird
    setWeight(row, col, 1, c, 3);        //Fish
    setWeight(row, col, 1, c, 4);        //Frog
    data[row][col].ch = c;
    data[row][col].displayCh = c;
}

// return an element from the matrix
int Matrix::getValue(int r, int c, int animal) const {
    if (animal == 1) {
        return data[r][c].weightMonkey;
    }
    else if (animal == 2) { 
        return data[r][c].weightBird;
    }
    else if (animal == 3) { 
        return data[r][c].weightFish;
    }
    else if (animal == 4) { 
        return data[r][c].weightFrog;
    } 
    else {
        return -1;
    } 
}

// print each row of the matrix
void Matrix::print(int caseNum, int animal) const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (caseNum == 0) {
                if (animal == 1) { 
                    std::cout << data[i][j].weightMonkey << " ";
                }
                else if (animal == 2) { 
                    std::cout << data[i][j].weightBird << " ";
                }
                else if (animal == 3) { 
                    std::cout << data[i][j].weightFish << " ";
                }
                else if (animal == 4) { 
                    std::cout << data[i][j].weightFrog << " ";
                }
                else {
                    std::cout << "Invalid Animal " << std::endl; 
                    return;
                }
                
            } 
            else if (caseNum == 1) {
                char c = data[i][j].ch;
                char display = data[i][j].displayCh;

                std::string background;
                std::string textColor;

                // choose the terrain colors
                if (c == '^') {
                    background = MOUNTAINBG;
                    textColor = MOUNTAINTEXT;
                }
                else if (c == '"') {
                    background = FORESTBG;
                    textColor = FORESTTEXT;
                }
                else if (c == '.') {
                    background = DESERTBG;
                    textColor = DESERTTEXT;
                }
                else if (c == ' ') {
                    background = PLAINSBG;
                    textColor = MOUNTAINTEXT;
                }
                else if (c == '~') {
                    background = WATERBG;
                    textColor = WATERTEXT;
                }

                // animals have priority over the highlighted path
                if (display == 'M' || display == 'B' ||
                    display == 'F' || display == 'G') {

                    textColor = ANIMALLIGHT;
                    background = "48;5;0"; // black
                }
                else if (data[i][j].highlighted) {
                    background = "48;5;226"; // yellow
                    textColor = "38;5;0";    // black
                    display = '*';          // makes the path visible even on plains
}

                std::cout << ESC << background << ";" << textColor
                        << "m" << display << RESET << " ";
            }
            
        }
        std::cout << std::endl;
    }
}

// delete each row first, then the array of row pointers
Matrix::~Matrix() {
    for (int i = 0; i < rows; i++) { 
        delete[] data[i];
    }
    delete[] data;
}

// deep copy so the new matrix has its own allocated data
Matrix::Matrix(const Matrix& other) {
    rows = other.rows;
    cols = other.cols;

    data = new Node*[rows]; // array of pointers for each row

    for (int i = 0; i < rows; i++) {
        data[i] = new Node[cols];

        for (int j = 0; j < cols; j++) {
            data[i][j] = other.data[i][j];
        }
    }
}
// deep copy when assigning to an existing matrix
Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        // delete the old matrix
        for (int i = 0; i < rows; i++) {
            delete[] data[i];
        }
        delete[] data;

        rows = other.rows;
        cols = other.cols;

        // allocate and copy the new matrix
        data = new Node*[rows];

        for (int i = 0; i < rows; i++) {
            data[i] = new Node[cols];

            for (int j = 0; j < cols; j++) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    return *this;
}
Map::Map() {
    weightedMap;
}
Map::Map(std::string file) { 
    weightedMap = fileToWeightedMap(file);
    
}

Matrix Map::fileToWeightedMap(std::string file) {
    Matrix result(23, 28);

    std::ifstream f(file);
    if (!f.is_open()) {
        throw std::runtime_error("Error opening file: " + file);
    }

    char c;
    int row = 0;
    int col = 0;

    while (row < 23 && f.get(c)) {
        bool traversed = false;

        if (c == '^') {
            result.setMountain(row, col, c);
            traversed = true;
        }
        else if (c == ' ') {
            result.setPlain(row, col, c);
            traversed = true;
        }
        else if (c == '"') {
            result.setForest(row, col, c);
            traversed = true;
        }
        else if (c == '.') {
            result.setDesert(row, col, c);
            traversed = true;
        }
        else if (c == '~') {
            result.setOcean(row, col, c);
            traversed = true;
        }

        // only store terrain characters, skip borders and newlines
        if (traversed) {
            
            col++;

            // move to the next row after 25 terrain characters
            if (col == 28) {
                col = 0;
                row++;
            }
        }
    }

    return result;
}

void Map::printColoredMap() { 
    weightedMap.print(1, -1);
}
char Matrix::getCurrNodeChar(int row, int col) { 
    return data[row][col].displayCh;
}
char Matrix::getOldNodeChar(int row, int col) { 
    return data[row][col].ch;
}
void Matrix::updateDispChar(int row, int col, char c) {
    data[row][col].displayCh = c;
}
char Map::getCurrChar(int row, int col) {
    return weightedMap.getCurrNodeChar(row, col);
}
char Map::getOriginalChar(int row, int col) {
    return weightedMap.getOldNodeChar(row, col);
}

void Map::placeCharacter(char c, Character& character) {
    static std::mt19937 generator(std::random_device{}());

    std::uniform_int_distribution<int> randomRow(0, 22);
    std::uniform_int_distribution<int> randomCol(0, 27);

    // prevent an endless loop for an unknown character
    if (c != 'M' && c != 'B' && c != 'F' && c != 'G') {
        return;
    }

    int row;
    int col;
    bool validSpot = false;

    do {
        row = randomRow(generator);
        col = randomCol(generator);

        char current = getCurrChar(row, col);
        char terrain = getOriginalChar(row, col);

        bool occupied = current == 'M' || current == 'B' || current == 'F' || current == 'G';

        if (!occupied) {
            if (c == 'M') {
                validSpot = terrain != '~' && terrain != '^';
            }
            else if (c == 'B') {
                validSpot = terrain != '.';
            }
            else if (c == 'F') {
                validSpot = terrain == '~';
            }
            else if (c == 'G') {
                validSpot = terrain != '^' && terrain != '.';
            }
        }
    } while (!validSpot);

    weightedMap.updateDispChar(row, col, c);
    character.posXCurrent = row;
    character.posYCurrent = col;

}

void Matrix::setHighlighted(int row, int col, bool highlighted) {
    if (row >= 0 && row < rows && col >= 0 && col < cols) {
        data[row][col].highlighted = highlighted;
    }
}

void Map::setHighlighted(int row, int col, bool highlighted) {
    weightedMap.setHighlighted(row, col, highlighted);
}

// move an animal one tile and restore the terrain behind it
bool Map::moveCharacter(Character& character, int row, int col) {
    int oldRow = character.posXCurrent;
    int oldCol = character.posYCurrent;

    // check both coordinates before accessing the map
    if (oldRow < 0 || oldRow >= 23 ||
        oldCol < 0 || oldCol >= 28 ||
        row < 0 || row >= 23 ||
        col < 0 || col >= 28) {
        return false;
    }

    // allow one horizontal or vertical step
    int rowDifference = std::abs(row - oldRow);
    int colDifference = std::abs(col - oldCol);

    if (rowDifference + colDifference != 1) {
        return false;
    }

    char animal = getCurrChar(oldRow, oldCol);
    char destination = getCurrChar(row, col);
    char terrain = getOriginalChar(row, col);

    // do not overwrite another animal
    if (destination == 'M' || destination == 'B' ||
        destination == 'F' || destination == 'G') {
        return false;
    }

    // check the animal's terrain restrictions
    bool allowed = false;

    if (animal == 'M') {
        allowed = terrain != '~' && terrain != '^';
    }
    else if (animal == 'B') {
        allowed = terrain != '.';
    }
    else if (animal == 'F') {
        allowed = terrain == '~';
    }
    else if (animal == 'G') {
        allowed = terrain != '^' && terrain != '.';
    }

    if (!allowed) {
        return false;
    }

    // restore the old tile without changing its original terrain
    weightedMap.updateDispChar(
        oldRow, oldCol, getOriginalChar(oldRow, oldCol)
    );

    // display the animal at the new tile
    weightedMap.updateDispChar(row, col, animal);

    // remove highlights from the tiles already reached
    setHighlighted(oldRow, oldCol, false);
    setHighlighted(row, col, false);

    // save the animal's new position
    character.posXCurrent = row;
    character.posYCurrent = col;

    return true;
}
