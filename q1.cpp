#include <iostream>
using namespace std;

#define INF 9999
#define MAX 10

void BFS(int adj[MAX][MAX], int n, int start) {
    int visited[MAX] = {0};
    int queue[MAX], front = -1, rear = -1;
    visited[start] = 1;
    queue[++rear] = start;
    cout << "BFS Traversal: ";
    while (front != rear) {
        int node = queue[++front];
        cout << node << " ";
        for (int i = 0; i < n; i++) {
            if (adj[node][i] == 1 && visited[i] == 0) {
                queue[++rear] = i;
                visited[i] = 1;
            }
        }
    }
    cout << endl;
}

void DFSUtil(int adj[MAX][MAX], int n, int start, int visited[MAX]) {
    visited[start] = 1;
    cout << start << " ";
    for (int i = 0; i < n; i++) {
        if (adj[start][i] == 1 && visited[i] == 0)
            DFSUtil(adj, n, i, visited);
    }
}

void DFS(int adj[MAX][MAX], int n, int start) {
    int visited[MAX] = {0};
    cout << "DFS Traversal: ";
    DFSUtil(adj, n, start, visited);
    cout << endl;
}

struct Edge {
    int u, v, w;
};

int find(int parent[], int i) {
    while (parent[i] != i)
        i = parent[i];
    return i;
}

void unionSet(int parent[], int u, int v) {
    int a = find(parent, u);
    int b = find(parent, v);
    parent[a] = b;
}

void Kruskal(int cost[MAX][MAX], int n) {
    Edge edges[MAX * MAX];
    int edgeCount = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (cost[i][j] != 0 && cost[i][j] != INF) {
                edges[edgeCount].u = i;
                edges[edgeCount].v = j;
                edges[edgeCount].w = cost[i][j];
                edgeCount++;
            }

    for (int i = 0; i < edgeCount - 1; i++)
        for (int j = 0; j < edgeCount - i - 1; j++)
            if (edges[j].w > edges[j + 1].w) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }

    int parent[MAX];
    for (int i = 0; i < n; i++)
        parent[i] = i;

    int minCost = 0;
    cout << "Edges in Minimum Spanning Tree (Kruskal):\n";
    for (int i = 0, e = 0; e < n - 1 && i < edgeCount; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;
        int setU = find(parent, u);
        int setV = find(parent, v);
        if (setU != setV) {
            cout << u << " - " << v << " : " << w << endl;
            minCost += w;
            unionSet(parent, setU, setV);
            e++;
        }
    }
    cout << "Total Cost: " << minCost << endl;
}

void Prim(int cost[MAX][MAX], int n) {
    int selected[MAX] = {0};
    int edges = 0;
    selected[0] = 1;
    int minCost = 0;
    cout << "Edges in Minimum Spanning Tree (Prim):\n";
    while (edges < n - 1) {
        int min = INF, x = 0, y = 0;
        for (int i = 0; i < n; i++)
            if (selected[i])
                for (int j = 0; j < n; j++)
                    if (!selected[j] && cost[i][j]) {
                        if (min > cost[i][j]) {
                            min = cost[i][j];
                            x = i;
                            y = j;
                        }
                    }
        cout << x << " - " << y << " : " << cost[x][y] << endl;
        minCost += cost[x][y];
        selected[y] = 1;
        edges++;
    }
    cout << "Total Cost: " << minCost << endl;
}

void Dijkstra(int cost[MAX][MAX], int n, int start) {
    int distance[MAX], visited[MAX];
    for (int i = 0; i < n; i++) {
        distance[i] = INF;
        visited[i] = 0;
    }
    distance[start] = 0;
    for (int count = 0; count < n - 1; count++) {
        int min = INF, u = -1;
        for (int i = 0; i < n; i++)
            if (!visited[i] && distance[i] <= min) {
                min = distance[i];
                u = i;
            }
        visited[u] = 1;
        for (int v = 0; v < n; v++)
            if (!visited[v] && cost[u][v] && cost[u][v] != INF &&
                distance[u] + cost[u][v] < distance[v])
                distance[v] = distance[u] + cost[u][v];
    }
    cout << "Dijkstra Shortest Paths from Node " << start << ":\n";
    for (int i = 0; i < n; i++)
        cout << "To " << i << " : " << distance[i] << endl;
}

int main() {
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    int adj[MAX][MAX], cost[MAX][MAX];
    cout << "Enter adjacency matrix (0 for no edge):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            cin >> adj[i][j];
            if (adj[i][j] == 0)
                cost[i][j] = INF;
            else
                cost[i][j] = adj[i][j];
        }

    int start;
    cout << "Enter starting vertex: ";
    cin >> start;

    BFS(adj, n, start);
    DFS(adj, n, start);
    Kruskal(cost, n);
    Prim(cost, n);
    Dijkstra(cost, n, start);

    return 0;
}
