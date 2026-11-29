
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

#define V 100

int main()
{
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    int graph[V][V];

    cout << "Enter adjacency matrix:\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> graph[i][j];
        }
    }

    int key[V], parent[V];
    bool mst[V] = {false};

    for (int i = 0; i < n; i++)
    {
        key[i] = INT_MAX;
        parent[i] = -1;
    }

    key[0] = 0;

    for (int count = 0; count < n - 1; count++)
    {
        int min = INT_MAX, u = -1;

        for (int v = 0; v < n; v++)
        {
            if (!mst[v] && key[v] < min)
            {
                min = key[v];
                u = v;
            }
        }

        if (u == -1)
        {
            cout << "Graph is disconnected!";
            return 0;
        }

        mst[u] = true;

        for (int v = 0; v < n; v++)
        {
            if (graph[u][v] != 0 && !mst[v] &&
                graph[u][v] < key[v])
            {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    int total = 0;

    cout << "\nMinimum Spanning Tree:\n";
    cout << "Edge\tWeight\n";

    for (int i = 1; i < n; i++)
    {
        cout << parent[i] << " - " << i
             << "\t" << graph[i][parent[i]] << endl;

        total += graph[i][parent[i]];
    }

    cout << "Total Minimum Cost = " << total << endl;

    return 0;
}
