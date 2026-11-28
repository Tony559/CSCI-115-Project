# NOTE LOG

- TODO
    - Use node instead of int datatype for matrix and in print just specify using 0 or 1 as an argument for which way it will display
    - Create graph from matrix, check left up right down, addEdge for each and error check for memory safety
    - Instead of int weight on fileToWeightedMap, use node and assign weight inside the node, so it has a character too
    - Save different weights to the node in matrix itself, save a weight for each character in the node, 
    so when dijkstra runs you can just call for their part of the node 
    - 
    
    - Graph must have character in each node, if character is monkey then == 1, etc... if nothing then == -1
- Flow: 
    - Reads from map1.txt file
    - Creates matrix from file with objects as 
    - //
    - //  
    - Select Character by name or coordinate
    - Select Coordinate 
    - Calculate dijkstra based on character to coordinate
    - Save path
    - Space to go forward 1 step in path
    - Button to stop moving on path
    - 




- Weights
    - Monkey - 
        - Mountain - 0
        - Plain    - 1
        - Forest   - 1
        - Desert   - 3
        - Ocean    - 0
    - Bird - 
        - Mountain - 1
        - Plain    - 1
        - Forest   - 1
        - Desert   - 0
        - Ocean    - 1
    - Fish - 
        - Mountain - 0
        - Plain    - 0
        - Forest   - 0
        - Desert   - 0
        - Ocean    - 1
    - Frog - 
        - Mountain - 0
        - Plain    - 2
        - Forest   - 3
        - Desert   - 0 
        - Ocean    - 1