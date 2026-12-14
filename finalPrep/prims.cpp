#include <iostream>
using namespace std;


const int V = 5;
int adj[V][V];
int parent[V];
int key[V];
bool visited[V];


void addEdge(int u, int v, int w)
{
    adj[u][v] = w;
    adj[v][u] = w;
}

int findMinVertex()
{
    int minValue = 9999999;
    int minVertex = -1;

    for(int v = 0; v < V; v++)
    {
        if(!visited[v] && key[v] < minValue)
        {
            minValue = key[v];
            minVertex = v;
        }
    }

    return minVertex;
}

void Prims(int start)
{
    for(int v = 0; v < V; v++)
    {
        parent[v] = -1;
        key[v] = 99999999;
        visited[v] = false;
    }
    key[start] = 0;


    for(int count = 0; count < V; count++)
    {
        int u = findMinVertex();
        if(u == -1) break;

        visited[u] = true;

        for(int v = 0; v < V; v++)
        {
            if(adj[u][v] != 0 && !visited[v])
            {
                if(adj[u][v] < key[v])
                {
                    key[v] = adj[u][v];
                    parent[v] = u;
                }
            }
        }
    }
}

void prims(int start)
{
    for(int v = 0; v < V; v++)
    {
        key[v] = 99999;
        visited[v] = false;
        parent[v] = -1;
    }
    key[start] = 0;


    for(int count = 0; count < V; count++)
    {
        int u = findMinVertex();
        if(u == -1) break;
        visited[u] = true;

        for(int v = 0; v < V; v++)
        {
            if(adj[u][v] != 0 && !visited[v])
            {
                if(adj[u][v] < key[v])
                {
                    key[v] = adj[u][v];
                    parent[v] = u;
                }
            }
        }
    }
}