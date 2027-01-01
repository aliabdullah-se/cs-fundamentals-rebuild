// // #include <iostream>
// // #include <vector>
// // using namespace std;

// // class Graph
// // {
// // private:
// //     int numVertices;
// //     bool isDirected;
// //     vector<vector<int>> adjMatrix;

// //     bool hasInvalidVertex(int u, int v) const
// //     {
// //         return u < 0 || u >= numVertices || v < 0 || v >= numVertices;
// //     }

// // public:
// //     Graph(int numVertices, bool isDirected = false)
// //     {
// //         this->numVertices = numVertices;
// //         this->isDirected = isDirected;
// //         adjMatrix.resize(numVertices, vector<int>(numVertices, 0));
// //     }

// //     void addEdge(int u, int v)
// //     {
// //         if (hasInvalidVertex(u, v))
// //         {
// //             cout << "Invalid edge" << endl;
// //             return;
// //         }

// //         adjMatrix[u][v] = 1;
// //         if (!isDirected)
// //         {
// //             adjMatrix[v][u] = 1;
// //         }
// //     }

// //     void removeEdge(int u, int v)
// //     {
// //         if (hasInvalidVertex(u, v))
// //         {
// //             cout << "Invalid edge" << endl;
// //             return;
// //         }

// //         adjMatrix[u][v] = 0;
// //         if (!isDirected)
// //         {
// //             adjMatrix[v][u] = 0;
// //         }
// //     }

// //     bool isEdge(int u , int v)
// //     {
// //         if(hasInvalidVertex(u,v))
// //         {
// //             cout << "Invalid edge" << endl;
// //             return false;
// //         }
// //         return adjMatrix[u][v];
// //     }

// //     void display()
// //     {
// //         cout << "Adjacency Matrix" << endl;
// //         for (int i = 0; i < numVertices; i++)
// //         {
// //             for (int j = 0; j < numVertices; j++)
// //             {
// //                 cout << adjMatrix[i][j] << " ";
// //             }
// //             cout << endl;
// //         }
// //     }
// // };

// // int main()
// // {
// //     Graph graph(5);

// //     graph.addEdge(0, 1);
// //     graph.addEdge(1, 2);
// //     graph.addEdge(3,1);
// //     graph.removeEdge(0, 1);
// //     graph.display();

// //     if(graph.isEdge(4,1))
// //     {
// //         cout<<"Edge Existed"<<endl;
// //     }
// //     else
// //     {
// //         cout<<"Edge Not Existed"<<endl;
// //     }

// //     return 0;
// // }

// #include <iostream>
// #include <vector>
// #include <limits>

// using namespace std;

// const int INF = numeric_limits<int>::max();

// class Graph
// {

// private:
//     int numVertices;
//     bool isDirected;
//     vector<vector<int>> adjMatrix;

// public:
//     Graph(int numVertices, bool isDirected = false)
//     {
//         this->numVertices = numVertices;
//         this->isDirected = isDirected;
//         adjMatrix.resize(numVertices, vector<int>(numVertices, INF));
//         for(int i = 0; i < numVertices; i++)
//             adjMatrix[i][i]= 0;   
        
//     }

//     bool hasInvalidVertex(int u, int v) const
//     {
//         return u < 0 || u >= numVertices || v < 0 || v >= numVertices;
//     }

//     void addEdge(int u, int v, int weight)
//     {
//         if (hasInvalidVertex(u, v))
//         {
//             cout << "Invalid vertices" << endl;
//             return;
//         }

//         adjMatrix[u][v] = weight;
//         if (!isDirected)
//         {
//             adjMatrix[v][u] = weight;
//         }
//     }

//     void removeEdge(int u, int v)
//     {
//         if (hasInvalidVertex(u, v))
//         {
//             cout << "Invalid vertices" << endl;
//             return;
//         }

//         adjMatrix[u][v] = INF;
//         if (!isDirected)
//         {
//             adjMatrix[v][u] = INF;
//         }
//     }

//     bool isEdge(int u, int v) const
//     {
//         if (hasInvalidVertex(u, v))
//         {
//             cout << "Invalid vertices" << endl;
//             return false;
//         }

//         return adjMatrix[u][v] != INF;
//     }

//     void displayGraph()
//     {
//         cout << "This is the required Adjacency Matrix" << endl;

//         for (int i = 0; i < numVertices; i++)
//         {
//             for (int j = 0; j < numVertices; j++)
//             {
//                 if (adjMatrix[i][j] == INF)
//                 {
//                     cout << "INF ";
//                 }
//                 else
//                 {
//                     cout << adjMatrix[i][j] << " ";
//                 }
//             }
//             cout<<endl;
//         }
//     }
// };

// int main()
// {
//     Graph G(5);
//     G.displayGraph ();

//     G.addEdge(2, 2, 10);
//     G.displayGraph ();
    
//     cout<<endl;
//     cout << G.isEdge(2, 2); // 1

//     G.removeEdge(2, 2);
//     G.displayGraph ();
    
//     cout<<endl;
//     cout << G.isEdge(2, 2); // 0
    
//     G.addEdge(2, 2, 10);
//     G.displayGraph();

//     cout<<endl;
//     cout << G.isEdge(2, 2); // 1

//     return 0;
// }

#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>
#include <queue>

using namespace std;

class Graph
{
private:
    int numVertices;
    bool isDirected;
    vector<vector<pair<int, int>>> adjList;

    bool hasInvalidVertex(int u, int v) const
    {
        return u < 0 || u >= numVertices || v < 0 || v >= numVertices;
    }
    
    void DFSUtility(int vertex, vector<bool>& visited)
    {
     visited[vertex] = true;   
    }

    void setNeighbor(int vertex, int neighbor, int weight)
    {
        for (pair<int, int>& edge : adjList[vertex])
        {
            if (edge.first == neighbor)
            {
                edge.second = weight;
                return;
            }
        }

        adjList[vertex].push_back({neighbor, weight});
    }

    void removeNeighbor(int vertex, int neighbor)
    {
        for (vector<pair<int, int>>::iterator it = adjList[vertex].begin();
             it != adjList[vertex].end(); ++it)
        {
            if (it->first == neighbor)
            {
                adjList[vertex].erase(it);
                return;
            }
        }
    }

public:
    Graph(int numVertices, bool isDirected = false)
        : numVertices(numVertices), isDirected(isDirected)
    {
        if (numVertices < 0)
        {
            throw invalid_argument("Number of vertices cannot be negative");
        }

        adjList.resize(numVertices);
    }

    void addEdge(int u, int v, int weight)
    {
        if (hasInvalidVertex(u, v))
        {
            cout << "Invalid vertices" << endl;
            return;
        }

        setNeighbor(u, v, weight);
        if (!isDirected && u != v)
        {
            setNeighbor(v, u, weight);
        }
    }

    void removeEdge(int u, int v)
    {
        if (hasInvalidVertex(u, v))
        {
            cout << "Invalid vertices" << endl;
            return;
        }

        removeNeighbor(u, v);
        if (!isDirected && u != v)
        {
            removeNeighbor(v, u);
        }
    }

    bool isEdge(int u, int v) const
    {
        if (hasInvalidVertex(u, v))
        {
            cout << "Invalid vertices" << endl;
            return false;
        }

        for (const pair<int, int>& edge : adjList[u])
        {
            if (edge.first == v)
            {
                return true;
            }
        }

        return false;
    }

     void DFS (int startVertex)
     {
        vector<bool>visited(numVertices,false)
        cout<<"Start DFS Traversal"<<endl;

        DFSUtility(startVertex,visited);
        cout<<endl;
     }

     void BFS(int startVertex)
     {
        vector<bool>visited(numVertices,false);
        queue<int> q;

        visited[startVertex] = true;
        q.push(startVertex);
         
        while(!q.empty())
        {
            int current = q.front();
            q.pop();

            cout<<current<<" ";
        }


     }

     void displayGraph() const
    {
        cout << "Adjacency List" << endl;
        for (int vertex = 0; vertex < numVertices; vertex++)
        {
            cout << vertex << ": ";
            for (const pair<int, int>& edge : adjList[vertex])
            {
                cout << "(" << edge.first << ", " << edge.second << ") ";
            }
            cout << endl;
        }
    }
};

int main()
{
    Graph graph(5);

    graph.addEdge(0, 1, 10);
    graph.addEdge(1, 2, 20);
    graph.addEdge(3, 1, 30);
    graph.displayGraph();

    cout << "Edge 0-1 exists: " << graph.isEdge(0, 1) << endl;

    graph.removeEdge(0, 1);
    cout << "Edge 0-1 exists after removal: " << graph.isEdge(0, 1) << endl;
    graph.displayGraph();

    return 0;
}