#include <iostream>
using namespace std;


const static int V = 5;
int adj[V][V];
bool visited[V];
int inDegree[V];

int q[V];
int front = 0, rear = 0;

void enqueue(int val) { q[rear++] = val; }
int dequeue() { return q[front++]; }
bool isEmpty() { return (front == rear); }

void addEdge(int u, int v)
{
    adj[u][v] = 1;
}

void BFS(int start)
{
    visited[start] = true;
    enqueue(start);

    while(!isEmpty())
    {
        int u = dequeue();

        for(int v = 0; v < V; v++)
        {
            if(adj[u][v] == 1 && !visited[v])
            {
                visited[v] = true;
                enqueue(v);
            }
        }
    }
}

void DFS(int u)
{
    visited[u] = true;

    for(int v = 0; v < V; v++)
    {
        if(adj[u][v] == 1 && !visited[v])
        {
            DFS(v);
        }
    }
}

bool cycleDetection(int u, int parent)
{
    visited[u] = true;

    for(int v = 0; v < V; v++)
    {
        if(adj[u][v] == 1 && !visited[v])
        {
            if(cycleDetection(v, u))
            {
                return true;
            }
        }
        if(adj[u][v] == 1 && visited[v] && v != parent)
        {
            return true;
        }
    }

    return false;
}


void topologicalSort()
{
    for(int u = 0; u < V; u++)
    {
        for(int v = 0; v < V; v++)
        {
            if(adj[u][v] == 1)
            {
                inDegree[v]++;
            }
        }
    }

    for(int v = 0; v < V; v++)
    {
        if(inDegree[v] == 0)
        {
            enqueue(v);
        }
    }

    int count = 0;
    while(front < rear)
    {
        int u = dequeue();
        count++;

        for(int v = 0; v < V; v++)
        {
            if(adj[u][v] == 1)
            {
                inDegree[v]--;

                if(inDegree[v] == 0)
                {
                    enqueue(v);
                }
            }
        }
    }
}
