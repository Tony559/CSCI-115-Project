OBJ = Utilities.o Character.o MatrixAndMap.o Graph.o
WARN = -Wall -Wextra -Wpedantic

main: Utilities.o Character.o MatrixAndMap.o Graph.o Utilities.h Character.h MatrixAndMap.h Graph.h main.cpp
	g++ -O0 $(WARN) $(OBJ) main.cpp -o main


MatrixAndMap.o: MatrixAndMap.cpp MatrixAndMap.h Character.h 
	g++ -c $(WARN) MatrixAndMap.cpp

Utilities.o: Utilities.cpp Utilities.h Character.h
	g++ -c $(WARN) Utilities.cpp 

Character.o: Character.cpp Character.h
	g++ -c $(WARN) Character.cpp

Graph.o: Graph.cpp Graph.h Utilities.h
	g++ -c $(WARN) Graph.cpp

clean:
	rm -f *.o main



