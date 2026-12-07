#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <climits>

using namespace std;

// Edge: {neighbour, weight}
using Edge = pair<int, int>;

// Prim's algorithm (Number of vertices, Adjacency list of vertices and edges)
long long prims(int Vertices, vector<vector<Edge>>& adj){
    /*
        Important: We can still push duplicate vertices into the heap. We don't need to prevent that when pushing. The selected[u] check handles duplicates when we pop them.
    */
    // minheap: {weight, vertex}
    // uses minheap to automatically track most minimum cost
    priority_queue<pair<int, int>, vector<pair<int,int>>, greater<pair<int,int>>> heap;

    vector<bool>selected(Vertices, false);

    // start at vertex 0 (weight 0, vertex 0)
    heap.push({0, 0});

    long long totalWeight = 0;
    int verticesSelected = 0;

    while(!heap.empty()){
        auto [weight, source_u] = heap.top(); heap.pop();

        // source node/vertex already selected into the MST
        if(selected[source_u]){
            continue;
        }

        // select source vertex u
        selected[source_u] = true;
        totalWeight= totalWeight + weight;
        verticesSelected++;

        // explore edges from source u
        for(auto[v, w] : adj[source_u]){
            if(!selected[v]){
                heap.push({w, v});
            }
        }

    }

    // Graph is disconnected: no MST exists
    if(verticesSelected != Vertices){
        return -1;
    }

    return totalWeight;
}

int main(){
    int Vertices = 4;

    vector<vector<Edge>> adj(Vertices);

    auto addEdge = [&](int source_u, int dest_v, int weight){
        adj[source_u].push_back({dest_v, weight});
        adj[dest_v].push_back({source_u, weight});
    };

    addEdge(0, 1, 2);
    addEdge(0, 3, 1);
    addEdge(1, 2, 5);
    addEdge(2, 3, 3);

    cout<<"MST weight: "<<prims(Vertices, adj);

    return 0;
}
/*
Output:
MST weight: 6
*/