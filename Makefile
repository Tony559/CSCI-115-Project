OBJ = Utilities.o Animal.o MatrixAndMap.o
WARN = -Wall -Wextra -Wpedantic

main: Utilities.o Animal.o MatrixAndMap.o Utilities.h Animal.h MatrixAndMap.h Graph.h
	g++ -O2 $(WARN) $(OBJ) main.cpp -o main


MatrixAndMap.o: MatrixAndMap.cpp MatrixAndMap.h Graph.o
	g++ -c $(WARN) Graph.o MatrixAndMap.cpp

Utilities.o: Utilities.cpp Utilities.h
	g++ -c $(WARN) Utilities.cpp 

Animal.o: Animal.cpp Animal.h
	g++ -c $(WARN) Animal.cpp

Graph.o: Graph.cpp Graph.h
	g++ -c $(WARN) Graph.cpp

clean:
	rm -f *.o main



