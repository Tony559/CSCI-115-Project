#ifndef MATRIXANDMAP_H
#define MATRIXANDMAP_H
#include "Utilities.h"
#include "Character.h"
#include <iostream>
#include <string>



    

    class Matrix {
    private:
        Node** data;
        int rows;
        int cols;
    public: 
        Matrix();
        Matrix(int r, int c);
        void setWeight(int row, int col, int val, char c, int animal);
        void setMountain(int row, int col, char c);
        void setForest(int row, int col, char c);
        void setPlain(int row, int col, char c);
        void setDesert(int row, int col, char c);
        void setOcean(int row, int col, char c);
        char getCurrNodeChar(int row, int col);
        char getOldNodeChar(int row, int col);
        int getValue(int r, int c, int animal) const;
        void updateDispChar(int row, int col, char c);
        void setHighlighted(int row, int col, bool highlighted);
        void print(int caseNum, int animal) const;

		Node& at(int r, int c) {
			return data[r][c];
		}

		int getRows() const {return rows;}
		int getCols() const {return cols;}

        ~Matrix();
        
        

        
        Matrix(const Matrix& other); // deep copy constructor
        Matrix& operator=(const Matrix& other);
        
};
    class Map {
    private:
        Matrix weightedMap;
    public:
        Map();
        Map(std::string file);
        Matrix fileToWeightedMap(std::string file);
        void printColoredMap();
        char getCurrChar(int row, int col);
        char getOriginalChar(int row, int col);
        void placeCharacter(char c, Character& character);
        void setHighlighted(int row, int col, bool highlighted);
    };






#endif
