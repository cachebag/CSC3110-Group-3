#include <iostream>
#include <iomanip>
#include <limits>
#include <map>
#include <vector>

using namespace std;

static const int NODE_COUNT = 10;

const string NODE_NAME[NODE_COUNT] = {};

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
    vector<Edge> edges;                     // List of undericted edges
    int edgeCount;                          // Current number of edges

    Graph() : edgeCount(0) {
        
        // Assign node names
        for(int i = 0; i < NODE_COUNT; i++) {
            nodes[i] = Node(i, NODE_NAME[i]);
        }

        // Initialize adjacency matrix
        for(int i = 0; i < NODE_COUNT; i++) {
            for(int j = 0; j < NODE_COUNT; j++) {
                adjMatrix[i][j] = INF;
            }
        }
    }

    // Add an undirected edge that links p1 and p2 with the specified weight
    // Updaes adjMatrix[p1][p2] as well as adjMatrix[p2][p1]
    void addUndirectedEdge(int p1, int p2, int weight) {
        adjMatrix[p1][p2] = weight;
        adjMatrix[p2][p1] = weight;

        edges[edgeCount].p1 = p1;
        edges[edgeCount].p2 = p2;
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

				if (adjMatrix[i][j] >= INF) {
					cout << setw(spaceWidth) << "INF";
				}
				else {
					cout << setw(spaceWidth) << adjMatrix[i][j];
				}
			}
			cout << endl;
		}

		cout << endl;
    }
};

/*
    TODO: 
        - Load data from external file.
        - Test adjacency matrix logic.
*/

int main() {

    Graph g;

    // FILE PARSING LOGIC

    g.printAdjMatrix(16);

    return 0;
}