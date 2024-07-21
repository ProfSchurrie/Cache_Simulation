#include <iostream>
#include <vector>
#include <stack>
#include <sstream>
#include <iomanip>
#include <unordered_map>
#include <unordered_set>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <fstream>

void writeVectorToFile(const std::vector<std::string>& vec, const std::string& filename) {
    // Create an ofstream object for writing to a file
    std::ofstream outFile(filename);
    
    // Check if the file was opened successfully
    if (!outFile) {
        std::cerr << "Error: Could not open file " << filename << " for writing." << std::endl;
        return;
    }
    
    // Write each string in the vector to the file, each on a new line
    for (const auto& str : vec) {
        outFile << str << "\n";
    }
    
    // Close the file
    outFile.close();
    
    if (outFile.fail()) {
        std::cerr << "Error: Could not close the file " << filename << " properly." << std::endl;
    }
}

// Utility function to convert a 64-bit pointer to a 32-bit unsigned integer
uint32_t pointerToUint32(const void* ptr) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ptr) % UINT32_MAX);
}

class PointerMapper {
public:
    uint32_t mapPointer(const void* ptr);

private:
    std::unordered_map<const void*, uint32_t> pointerToUintMap;
    std::unordered_set<uint32_t> takenUint32s;
};

uint32_t PointerMapper::mapPointer(const void* ptr) {
    auto it = pointerToUintMap.find(ptr);
    if (it != pointerToUintMap.end()) {
        return it->second;
    }

    uint32_t candidate = pointerToUint32(ptr);
    while (takenUint32s.find(candidate) != takenUint32s.end()) {
        candidate = (candidate + 1) % UINT32_MAX;
    }

    pointerToUintMap[ptr] = candidate;
    takenUint32s.insert(candidate);

    return candidate;
}

template <typename T>
std::string addrToString(T* ptr, PointerMapper mapper) {
    u_int32_t addr32 = mapper.mapPointer(ptr);
    return std::to_string(addr32);
}

class Graph {
public:
    Graph(int vertices);
    ~Graph();
    void addEdge(int v, int w);
    void DFS(int startVertex);
    void generateRandomGraph(int vertices);
    std::vector<std::string> get_instructions();

private:
    int vertices; // Anzahl der Knoten
    int **adjMatrix; // Adjazenzmatrix
    void DFSUtil(int v, bool visited[]);
    std::vector<std::string> instructions; 
    PointerMapper mapper;
};

Graph::Graph(int vertices) {
    this->vertices = vertices;
    adjMatrix = new int*[vertices];
    for (int i = 0; i < vertices; ++i) {
        adjMatrix[i] = new int[vertices];
        for (int j = 0; j < vertices; ++j) {
            instructions.push_back("W," + addrToString(&adjMatrix[i][j], mapper) + "," + std::to_string(0));
            adjMatrix[i][j] = 0;
        }
    }
}

Graph::~Graph() {
    for (int i = 0; i < vertices; ++i) {
        delete[] adjMatrix[i];
    }
    delete[] adjMatrix;
}

void Graph::addEdge(int v, int w) {
    instructions.push_back("W," + addrToString(&adjMatrix[v][w], mapper) + "," + std::to_string(0));
    adjMatrix[v][w] = 1; // Direkte Verbindung von v nach w
    instructions.push_back("W," + addrToString(&adjMatrix[w][v], mapper) + "," + std::to_string(1));
    adjMatrix[w][v] = 1; // Da ungerichteter Graph, auch von w nach v
}

void Graph::DFSUtil(int v, bool visited[]) {
    instructions.push_back("R," + addrToString(&visited[v], mapper));
    instructions.push_back("W," + addrToString(&visited[v], mapper) + "," + std::to_string(1));
    visited[v] = true;
    std::cout << v << " ";
    for (int i = 0; i < vertices; ++i) {
        instructions.push_back("R," + addrToString(&visited[i], mapper));
        instructions.push_back("R," + addrToString(&adjMatrix[v][i], mapper));
        if (adjMatrix[v][i] == 1 && !visited[i]) {
            DFSUtil(i, visited);
        }
    }
}

void Graph::DFS(int startVertex) {
    bool *visited = new bool[vertices];
    instructions.push_back("W," + addrToString(&visited, mapper) + "," + addrToString(visited, mapper));
    for (int i = 0; i < vertices; ++i) {
        instructions.push_back("W," + addrToString(&visited[i], mapper) + "," + std::to_string(0));
        visited[i] = false;
    }
    DFSUtil(startVertex, visited);
    delete[] visited;
}

void Graph::generateRandomGraph(int vertices) {
    if (vertices < 2) {
        return;
    }
    
    std::srand(std::time(0));

    // Start by creating a spanning tree
    for (int i = 1; i < vertices; ++i) {
        int randomVertex = std::rand() % i;
        addEdge(i, randomVertex);
    }

    // Add random additional edges to increase the graph's complexity
    int additionalEdges = (vertices * (vertices - 1) / 4); // Arbitrary choice for additional edges
    for (int i = 0; i < additionalEdges; ++i) {
        int v = std::rand() % vertices;
        int w = std::rand() % vertices;
        if (v != w && adjMatrix[v][w] == 0) {
            addEdge(v, w);
        }
    }
}

std::vector<std::string> Graph::get_instructions(){
    return instructions;
}

int main() {
    Graph g(20); // Graph mit 5 Knoten

    g.generateRandomGraph(10);

    g.DFS(0);

    std::vector<std::string> instructions = g.get_instructions();

    for(int i = 0;i < instructions.size(); i++){
        std::cout << instructions[i] << std::endl;
    }

    writeVectorToFile(instructions, "dfs.csv");

    std::cout << "Tiefensuche (DFS) startend von Knoten 0:\n";
    g.DFS(0);

    return 0;
}
