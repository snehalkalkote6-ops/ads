#include <iostream>
#include <limits.h>
using namespace std;

#define V 6

string city[V] = {"Pune","Mumbai","Nashik","Nagpur","Sambhajinagar","Kolhapur"};

int getIndex(string name)
{
    for(int i=0;i<V;i++)
    {
        if(city[i]==name)
            return i;
    }
    return -1;
}

int minDistance(int dist[], bool sptSet[])
{
    int min = INT_MAX, min_index;

    for(int v=0; v<V; v++)
    {
        if(!sptSet[v] && dist[v] <= min)
        {
            min = dist[v];
            min_index = v;
        }
    }

    return min_index;
}

void printPath(int parent[], int j)
{
    if(parent[j] == -1)
        return;

    printPath(parent, parent[j]);
    cout << " -> " << city[j];
}

void dijkstra(int graph[V][V], int src, int dest)
{
    int dist[V];
    bool sptSet[V];
    int parent[V];

    for(int i=0;i<V;i++)
    {
        dist[i] = INT_MAX;
        sptSet[i] = false;
        parent[i] = -1;
    }

    dist[src] = 0;

    for(int count=0; count<V-1; count++)
    {
        int u = minDistance(dist, sptSet);
        sptSet[u] = true;

        for(int v=0; v<V; v++)
        {
            if(!sptSet[v] && graph[u][v] &&
               dist[u] != INT_MAX &&
               dist[u] + graph[u][v] < dist[v])
            {
                parent[v] = u;
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "\nShortest Distance: " << dist[dest] << endl;
    cout << "Path: " << city[src];
    printPath(parent, dest);
    cout << endl;
}

int main()
{
    int graph[V][V] =
    {
        {0,4,6,0,0,7},
        {4,0,5,9,0,0},
        {6,5,0,8,3,0},
        {0,9,8,0,6,0},
        {0,0,3,6,0,5},
        {7,0,0,0,5,0}
    };

    string source,destination;

    cout << "Available Cities:\n";
    for(int i=0;i<V;i++)
        cout << city[i] << endl;

    cout << "\nEnter Source City: ";
    cin >> source;

    cout << "Enter Destination City: ";
    cin >> destination;

    int src = getIndex(source);
    int dest = getIndex(destination);

    if(src == -1 || dest == -1)
    {
        cout << "Invalid city name!" << endl;
        return 0;
    }

    dijkstra(graph, src, dest);

    return 0;
} 