#include <iostream>
using namespace std;


const int V = 5;
int adj[V][V];
int pred[V];
int dist[V];
bool visited[V];

int addEdge(int u, int v, int w)
{
    adj[u][v] = w;
}

int getMinVertex()
{
    int minValue = 999999;
    int minVertex = -1;

    for(int v = 0; v < V; v++)
    {
        if(!visited[v] && dist[v] < minValue)
        {
            minValue = dist[v];
            minValue = v;
        }
    }

    return minVertex;
}

void dijkstra(int start)
{
    for(int v = 0; v < V; v++)
    {
        dist[v] = 999999;
        pred[v] = -1;
        visited[v] = -1;
    }
    dist[start] = 0;


    for(int count = 0; count < V; count++)
    {
        int u = getMinVertex();
        if(u == -1) break;

        for(int v = 0; v < V; v++)
        {
            if(!visited[v] && adj[u][v] != 0)
            {
                if(dist[u] + adj[u][v] < dist[v])
                {
                    dist[v] = dist[u] + adj[u][v];
                    pred[v] = u;
                }
            }
        }    
    }
}


void dijkstra(int start)
{
    for(int v = 0; v < V; v++)
    {
        pred[v] = -1;
        dist[v] = 99999999;
        visited[v] = false;
    }
    dist[start] = 0;


    for(int count = 0; count < V; count++)
    {
        int u = getMinVertex();
        if(u == -1) break;

        for(int v = 0; v < V; v++)
        {
            if(adj[u][v] != 0 && !visited[v])
            {
                if(dist[u] + adj[u][v] < dist[v])
                {
                    dist[v] = adj[u][v] + dist[u];
                    pred[v] = u;
                }
            }
        }
    }
}