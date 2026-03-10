#include <iostream>
#include <iomanip>
#include <limits>
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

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

    // Large positive sentinel
    // This lets us add weights without overflowing into negative values
    static constexpr int INF = numeric_limits<int>::max() / 2;

    struct Edge {
        int p1;
        int p2;
        int weight;
    };

    int nodeCount;
    vector<Node> nodes;
    vector<vector<int>> adjMatrix;
    vector<Edge> edges;

    explicit Graph(int nodeCount)
        : nodeCount(nodeCount),
          nodes(nodeCount),
          adjMatrix(nodeCount, vector<int>(nodeCount, INF)) {

        // Assign node names
        for (const auto& pair : NODE_NAMES) {
            nodes[pair.second] = Node(pair.second, pair.first);
        }
    }

    // Add an undirected edge that links p1 and p2 with the specified weight
    void addUndirectedEdge(int p1, int p2, int weight) {
        if (p1 < 0 || p1 >= nodeCount || p2 < 0 || p2 >= nodeCount) {
            cout << "Invalid edge indices: " << p1 << " <-> " << p2 << endl;
            return;
        }
        adjMatrix[p1][p2] = weight;
        adjMatrix[p2][p1] = weight;
        edges.push_back({p1, p2, weight});
    }

    // Adds a directed edge from p1 to p2 with the specified weight
    // Note: This is not symmetric, so we only add one edge
    void addDirectedEdge(int from, int to, int weight) {
        if (from < 0 || from >= nodeCount || to < 0 || to >= nodeCount) {
            cout << "Invalid edge indices: " << from << " -> " << to << endl;
            return;
        }
        adjMatrix[from][to] = weight;
        edges.push_back({from, to, weight});
    }

    void printAdjMatrix(int spaceWidth) {
        cout << "\nAdjacency Matrix:" << endl << endl;

        // Header row
        cout << left;
        cout << setw(spaceWidth) << "";
        for (int j = 0; j < nodeCount; j++) {
            cout << setw(spaceWidth) << (" " + nodes[j].name);
        }
        cout << endl;

        // Separator row
        cout << setw(spaceWidth) << "";
        for (int i = 0; i < (nodeCount * spaceWidth); i++) {
            cout << "-";
        }
        cout << endl;

        // Rows
        for (int i = 0; i < nodeCount; i++) {
            cout << setw(spaceWidth) << nodes[i].name << "|";

            for (int j = 0; j < nodeCount; j++) {
                if (adjMatrix[i][j] == INF) {
                    cout << setw(spaceWidth) << "INF";
                } else {
                    cout << setw(spaceWidth) << adjMatrix[i][j];
                }
            }
            cout << endl;
        }

        cout << endl;
    }
};

// Reads the provided file and returns a vector<string> containing every line
vector<string> parseFile(const string& fileName) {
    ifstream file(fileName);

    vector<string> lines;

    if (!file.is_open()) {
        cout << "Error opening file: " << fileName << endl;
        return lines;
    }

    string line;
    while (getline(file, line)) {
        lines.push_back(line);
    }

    file.close();

    return lines;
}

// Loads the node names, uses a comma delimiter
void loadNames(vector<string>& lines) {
    if (lines.empty()) {
        cout << "Error: file is empty." << endl;
        return;
    }

    string line = lines.at(0);

    stringstream ss(line);
    string name;
    int nodeID = 0;
    while (getline(ss, name, ',')) {
        NODE_NAMES.insert({name, nodeID});
        nodeID++;
    }

    // Pop first line
    lines.erase(lines.begin());
}

// Loads edge data, using a comma delimiter
void loadData(Graph& g, vector<string>& lines) {
    int lineCount = 0;
    for (const string& line : lines) {

        stringstream ss(line);
        string cell;

        string p1;
        string p2;
        int weight = 0;

        int cellIndex = 0;
        bool parseError = false;

        while (getline(ss, cell, ',')) {
            switch (cellIndex) {
                case 0: {
                    p1 = cell;
                    break;
                }
                case 1: {
                    p2 = cell;
                    break;
                }
                case 2: {
                    try {
                        weight = stoi(cell);
                    } catch (const exception&) {
                        cout << "Invalid weight on line " << (lineCount + 1)
                             << ": \"" << cell << "\" — skipping." << endl;
                        parseError = true;
                    }
                    break;
                }
                default:
                    break;
            }
            cellIndex++;
        }

        if (parseError || cellIndex < 3) {
            cout << "Malformed line " << (lineCount + 1)
                 << ": \"" << line << "\" — skipping." << endl;
            lineCount++;
            continue;
        }

        if (NODE_NAMES.count(p1) == 0 || NODE_NAMES.count(p2) == 0) {
            cout << "Unknown node on line " << (lineCount + 1)
                 << ": \"" << p1 << "\" or \"" << p2 << "\" — skipping." << endl;
            lineCount++;
            continue;
        }

        g.addDirectedEdge(NODE_NAMES.at(p1), NODE_NAMES.at(p2), weight);
        lineCount++;
    }
}

int main() {

    vector<string> lines = parseFile("data.csv");

    loadNames(lines);

    Graph g(static_cast<int>(NODE_NAMES.size()));

    loadData(g, lines);

    g.printAdjMatrix(8);

    return 0;
}
