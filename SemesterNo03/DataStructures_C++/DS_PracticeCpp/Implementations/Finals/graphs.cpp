// #include <iostream>
// #include <vector>
// using namespace std;

// class Graph
// {
// private:
//     int numVertices;
//     bool isDirected;
//     vector<vector<int>> adjMatrix;

//     bool hasInvalidVertex(int u, int v) const
//     {
//         return u < 0 || u >= numVertices || v < 0 || v >= numVertices;
//     }

// public:
//     Graph(int numVertices, bool isDirected = false)
//     {
//         this->numVertices = numVertices;
//         this->isDirected = isDirected;
//         adjMatrix.resize(numVertices, vector<int>(numVertices, 0));
//     }

//     void addEdge(int u, int v)
//     {
//         if (hasInvalidVertex(u, v))
//         {
//             cout << "Invalid edge" << endl;
//             return;
//         }

//         adjMatrix[u][v] = 1;
//         if (!isDirected)
//         {
//             adjMatrix[v][u] = 1;
//         }
//     }

//     void removeEdge(int u, int v)
//     {
//         if (hasInvalidVertex(u, v))
//         {
//             cout << "Invalid edge" << endl;
//             return;
//         }

//         adjMatrix[u][v] = 0;
//         if (!isDirected)
//         {
//             adjMatrix[v][u] = 0;
//         }
//     }

//     bool isEdge(int u , int v)
//     {
//         if(hasInvalidVertex(u,v))
//         {
//             cout << "Invalid edge" << endl;
//             return false;
//         }
//         return adjMatrix[u][v];
//     }

//     void display()
//     {
//         cout << "Adjacency Matrix" << endl;
//         for (int i = 0; i < numVertices; i++)
//         {
//             for (int j = 0; j < numVertices; j++)
//             {
//                 cout << adjMatrix[i][j] << " ";
//             }
//             cout << endl;
//         }
//     }
// };

// int main()
// {
//     Graph graph(5);

//     graph.addEdge(0, 1);
//     graph.addEdge(1, 2);
//     graph.addEdge(3,1);
//     graph.removeEdge(0, 1);
//     graph.display();

//     if(graph.isEdge(4,1))
//     {
//         cout<<"Edge Existed"<<endl;
//     }
//     else
//     {
//         cout<<"Edge Not Existed"<<endl;
//     }

//     return 0;
// }

#include <iostream>
#include <vector>
using namespace std;

class Graph
{

private:
    int numVertices;
    bool isDriected;
    vector<vector<int>> adjMatrix;

public:
    Graph(int numVertices, int isDirected = false)
    {
        this->numVertices = numVertices;
        this->isDriected = isDirected;
        adjMatrix.resize(numVertices, vector<int>(numVertices, 0));
    }

    bool hasValidVertex(int u , int v)
    {
        return (u <= numVertices && u <= numVertices && u < 0 && v < 0)
    }

    void addEdge(int u, int v)
    {
        if(!hasValidVertex)
        {
            cout<< "Invalid Vertices"<<" "<<endl;
            return;        
        }

    }

    void displayGraph()
    {
        cout << "This is the required Adjacency Matrix" << endl;

        for (int i = 0; i < numVertices; i++)
        {
            for (int j = 0; j < numVertices; j++)
            {
                cout<< adjMatrix[i][j] <<" ";
            }
            cout<<endl;
        }
    }
};

int main()
{
    Graph G(5);
    G.displayGraph ();

    addEdge(2,2);
    G.displayGraph ();
    
    cout<<endl;
    cout << isEdge(2,2);   // 1

    removeEdge(2,2);
    G.displayGraph ();
    
    cout<<endl;
    cout << isEdge(2,2);    // 0
    
    addEdge(2,2);
    G.displayGraph();

    cout<<endl;
    cout << isEdge(2,2);    //1

    return 0;
}