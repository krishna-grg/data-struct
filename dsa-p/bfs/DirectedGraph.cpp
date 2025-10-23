#include <iostream>
#include <string>
#include <queue>
#include <stack>
using namespace std;

static const int maxSize = 30;

class Vertex {
public:
    string name;
    Vertex(string n) { name = n; }
};

class DirectedGraph {
private:
    int nVertices;
    int nEdges;
    int adj[maxSize][maxSize];      // adjacency matrix
    Vertex* vertexList[maxSize];    // vertex list

    int getIndex(string vertexName) {
        for (int i = 0; i < nVertices; i++) {
            if (vertexList[i]->name == vertexName)
                return i;
        }
        throw runtime_error("Vertex not found: " + vertexName);
    }

public:
    DirectedGraph() {
        nVertices = 0;
        nEdges = 0;
        for (int i = 0; i < maxSize; i++)
            for (int j = 0; j < maxSize; j++)
                adj[i][j] = 0;  // no edges initially
    }

    void insertVertex(string vertexName) {
        vertexList[nVertices++] = new Vertex(vertexName);
    }

    void insertEdge(string source, string destination) {
        int u = getIndex(source);
        int v = getIndex(destination);
        if (adj[u][v] == 0) {
            adj[u][v] = 1;   // edge from source → destination
            nEdges++;
        }
    }

    void display() {
        cout << "\nAdjacency Matrix:\n";
        for (int i = 0; i < nVertices; i++) {
            for (int j = 0; j < nVertices; j++)
                cout << adj[i][j] << " ";
            cout << endl;
        }
    }

    void bfsTraversal(string startName) {
        bool visited[maxSize] = {false};   // Track visited vertices
        queue<int> q;                      // BFS queue

        int startIndex = getIndex(startName);
        visited[startIndex] = true; // the visited vertices are pushed into queue
        q.push(startIndex);

        cout << "\nBFS starting from " << startName << ": ";

        while (!q.empty()) {
            int current = q.front();
            q.pop();
            cout << vertexList[current]->name << " ";

            // Visit all adjacent vertices
            for (int i = 0; i < nVertices; i++) { // for the no. vertices times
                if (adj[current][i] != 0 && !visited[i]) { //if the vertex is not visted and its not euqalt to zero
                    q.push(i);
                    visited[i] = true;
                    
                }
            }
        }
        cout << endl;
    }

    //hit deadend or null , then trackback
    void dfsTravel(string startVertex) {
        bool visited[maxSize] = {false};
        stack<int> stk;

        int startIndex = getIndex(startVertex);
        stk.push(startIndex);

        cout << "DFS starting from " << startVertex << ": ";
        while (!stk.empty()){

            int curr_index = stk.top();
            stk.pop();

            if (!visited[curr_index]) {
                visited[curr_index] = true;
                cout << vertexList[curr_index]->name << " ";
            }
           
            for (int i=nVertices-1; i >= 0; i--) {
                if (visited[i] == false && adj[curr_index][i] != 0) {
                    stk.push(i); 
                }
            }
        }

         cout << endl;                                                                                                                                                             
    }
};

int main() {
    DirectedGraph g;

    g.insertVertex("A");
    g.insertVertex("B");
    g.insertVertex("C");
    g.insertVertex("D");
    g.insertVertex("E");

    g.insertEdge("A", "B");
    g.insertEdge("A", "C");
    g.insertEdge("B", "D");
    g.insertEdge("C", "E");

    g.display();

    g.bfsTraversal("A");
    g.dfsTravel("A");

    return 0;
}
