#include <iostream>
#include <vector>
using namespace std;

class Graph
{
private:
    int numVertices;
    bool isDirected;
    vector<vector<int>> adjMatrix;

public:
    Graph(int numVertices, bool isDirected = false)
    {
        this->numVertices = numVertices;
        this->isDirected = isDirected;
        adjMatrix.resize(numVertices, vector<int>(numVertices, 0));
    }

    void addEdge(int u, int v)
    {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices)
        {
            cout << "Invalid edge" << endl;
            return;
        }

        adjMatrix[u][v] = 1;
        if (!isDirected)
        {
            adjMatrix[v][u] = 1;
        }
    }

    void removeEdge(int u, int v)
    {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices)
        {
            cout << "Invalid edge" << endl;
            return;
        }

        adjMatrix[u][v] = 0;
        if (!isDirected)
        {
            adjMatrix[v][u] = 0;
        }
    }

    void display()
    {
        cout << "Adjacency Matrix" << endl;
        for (int i = 0; i < numVertices; i++)
        {
            for (int j = 0; j < numVertices; j++)
            {
                cout << adjMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main()
{
    Graph graph(5);

    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.removeEdge(0, 1);
    graph.display();

    return 0;
}