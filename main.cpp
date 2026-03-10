#include <iostream>
#include <iomanip>
#include <limits>
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

// Defined in line for now. Should be properly updated in loadNames() function
const int NODE_COUNT = 5;

map<string, int> NODE_NAMES;

class Node {
    public:
    
    int index;
    string name;

    Node() : index(-1), name("?") {}
    Node(int index, string name) : index(index), name(name) {}
};

class Graph {
    public:

    const int INF = -999;
    
    struct Edge {
        int p1;         // Endpoint 1
        int p2;         // Endpoint 2;
        int weight;     // Weight/Distance
    };

    Node nodes[NODE_COUNT];                 // Nodes
    int adjMatrix[NODE_COUNT][NODE_COUNT];  // Adjacency Matrix
    Edge edges[NODE_COUNT];                 // List of undericted edges
    int edgeCount;                          // Current number of edges

    Graph() : edgeCount(0) {
    
        // Assign node names
        for(const auto& pair : NODE_NAMES) {
            nodes[pair.second] = Node(pair.second, pair.first);
        }

        // Initialize adjacency matrix
        for(int i = 0; i < NODE_COUNT; i++) {
            for(int j = 0; j < NODE_COUNT; j++) {
                adjMatrix[i][j] = INF;
            }
        }
    }

    // Add an undirected edge that links p1 and p2 with the specified weight
    // Updates adjMatrix[p1][p2] as well as adjMatrix[p2][p1]
    void addUndirectedEdge(int p1, int p2, int weight) {
        adjMatrix[p1][p2] = weight;
        adjMatrix[p2][p1] = weight;

        edges[edgeCount].p1 = p1;
        edges[edgeCount].p2 = p2;
        edges[edgeCount].weight = weight;
        edgeCount++;
    }

    // Adds a directed edge that links from (p1) and to (p2) with the specified weight
    // Updates adjMatrix[p1][p2] only.
    void addDirectedEdge(int from, int to, int weight) {
        adjMatrix[from][to] = weight;

        edges[edgeCount].p1 = from;
        edges[edgeCount].p2 = to;
        edges[edgeCount].weight = weight;
        edgeCount++;
    }

    // Prints adjacency matrix
    void printAdjMatrix(int spaceWidth) {
		cout << "\nAdjacency Matrix:" << endl << endl;

		// Header row
		cout << left;
		cout << setw(spaceWidth) << "";
		for (int j = 0; j < NODE_COUNT; j++) {
			cout << setw(spaceWidth) << (" " + nodes[j].name);
		}
		cout << endl;

		cout << setw(spaceWidth) << "";
		// Separator row
		for (int i = 0; i < (NODE_COUNT * spaceWidth); i++) {
			cout << "-";
		}
		cout << endl;

		// Rows
		for (int i = 0; i < NODE_COUNT; i++) {
			cout << setw(spaceWidth) << nodes[i].name << "|";

			for (int j = 0; j < NODE_COUNT; j++) {
				cout << setw(spaceWidth) << adjMatrix[i][j];
			}
			cout << endl;
		}

		cout << endl;
    }
};

// Reads the provided file and returns a vector<string> containing every line in the file
vector<string> parseFile(string fileName) {
    std::ifstream file(fileName);
    
    vector<string> lines;

    if(!file.is_open()) {
        cout << "Error opening file: " << fileName << endl;
        return lines;
    }
    
    string line;
    while(getline(file, line)) {
        lines.push_back(line);
    }

    file.close();

    return lines;
}

// Loads the node names, uses a comma delimiter
void loadNames(vector<string>& lines) {
    string line = lines.at(0);

    stringstream ss(line);
    string name;
    int nodeID = 0;
    while(getline(ss, name, ',')) {
        NODE_NAMES.insert({name, nodeID});
        nodeID++;
    }

    // Pop first line
    lines.erase(lines.begin());
}

// Loads the node data, uses a comma delimiter
void loadData(Graph& g, vector<string>& lines) {
    int lineCount = 0;
    // Handle data parsing
    for(const string& line : lines) {

        stringstream ss(line);
        string cell;
        
        // Graph edge temp variables
        string p1;
        string p2;
        int weight;
        
        int cellIndex = 0;
        while(getline(ss, cell, ',')) {
            // Handle data parsing
            switch(cellIndex) {
                case 0: {
                    p1 = cell;
                    break;
                }
                case 1: {
                    p2 = cell;
                    break;
                }
                case 2: {
                    weight = stoi(cell);
                    break;
                }
                default: {
                    cout << "An error occured while trying to parse line " << (lineCount+1) << "." << endl;
                    break;
                }
            }
            cellIndex++;
        }
        g.addDirectedEdge(NODE_NAMES.at(p1), NODE_NAMES.at(p2), weight);
        lineCount++;
    }

}

int main() {

    vector<string> lines = parseFile("data.csv");

    for(string l : lines) {
        cout << l << endl;
    }

    loadNames(lines);

    Graph g;

    loadData(g, lines);

    g.printAdjMatrix(8);

    return 0;
}