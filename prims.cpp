#include<iostream>
#define SIZE 10
#define INFINITY 999
using namespace std;

int graph[SIZE][SIZE];
int vertex, v1, v2;

void get_data()
{
    int len, n;

    cout << "\nEnter number of cities: ";
    cin >> vertex;

    cout << "\nEnter number of edges: ";
    cin >> n;

    cout << "\nEnter edges and weights ";

    for(int i = 0; i < n; i++)
    {
        cout << "\nEnter Edge by V1 and V2: ";
        cin >> v1 >> v2;

        cout << "Enter Distance between them: ";
        cin >> len;

        graph[v1][v2] = graph[v2][v1] = len;
    }
}

void printmatrix()
{
    cout << "\nAdjacency Matrix:\n";

    for(int i = 0; i < vertex; i++)
    {
        for(int j = 0; j < vertex; j++)
            cout << " " << graph[i][j];

        cout << "\n";
    }
}

void find_PrimsMST()
{
    int select[SIZE], i, j, k, min_dist, total = 0;

    for(i = 0; i < vertex; i++)
        select[i] = 0;

    cout << "\nMinimum Spanning Tree\n";

    select[0] = 1;   // Start from city 0

    for(k = 1; k < vertex; k++)
    {
        min_dist = INFINITY;

        for(i = 0; i < vertex; i++)
        {
            for(j = 0; j < vertex; j++)
            {
                if(graph[i][j] &&
                  ((select[i] && !select[j]) || (!select[i] && select[j])))
                {
                    if(graph[i][j] < min_dist)
                    {
                        min_dist = graph[i][j];
                        v1 = i;
                        v2 = j;
                    }
                }
            }
        }

        cout << "\nEdge (" << v1 << " - " << v2 << ") = " << min_dist;

        select[v1] = select[v2] = 1;
        total = total + min_dist;
    }

    cout << "\nTotal Distance: " << total << "\n";
}

int main()
{
    // Initialize graph to 0
    for(int i = 0; i < SIZE; i++)
        for(int j = 0; j < SIZE; j++)
            graph[i][j] = 0;

    cout << "\nPrim's Algorithm";

    get_data();
    printmatrix();
    find_PrimsMST();

    return 0;
}