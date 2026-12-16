/*
    We translate execution to C++ We use:
    1. Adjacency list.
    2. Distances Vector.
    3. STL min-heap  (priority_queue).

    We will make the code print each relaxation sot hat we can trace its output.
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <functional>

using namespace std;

int main(){
    const int Vertices = 6;

    //Adjacency list: { neighbour, weight_or_cost }
    vector<vector<pair<int, int>>> adj (Vertices + 1);

    auto addEdge = [&](int u, int v, int w){
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // push back twice because undirected graph
    };

    // create graph as per: https://docs.google.com/document/d/1mzESjYs-wsfw7WGriPTbT1VSYA51i__zd4HmZNvMv0o/edit?tab=t.10fgdptevbyq
    addEdge(1, 2, 1);
    addEdge(1, 3, 5);
    addEdge(2, 3, 3);
    addEdge(2, 4, 10);
    addEdge(2, 5, 8);
    addEdge(3, 5, 2);
    addEdge(4, 5, 3);
    addEdge(4, 6, 2);
    addEdge(5, 6, 7);

    // distances vector. Initially every distance is infinity.
    vector<int>dist(Vertices + 1, INT_MAX);

    // min-heap: (distance, vertex)
    priority_queue< pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> min_heap;

    // choose the source vertex
    int source = 1;
    //  distance from source to current source=0. We update it at it's index 1 -> 1 = 0
    dist[source] = 0;
    min_heap.push({0, source});

    while(!min_heap.empty()){
        // Get the vertex with the smallest KNOWN distance
        auto [currentDist, u] = min_heap.top(); min_heap.pop();

        // ignore outdated heap entries i.e. the current distance from QUEUE is not equal to what we have in the known_distances array
        if (currentDist != dist[u]){
            continue; // IS THIS THE VISITED LOGIC?
        }

        cout<<endl<<"Processing vertex "<< u <<", distance="<<currentDist<<endl;

        // examine every neighbour of u
        for(auto [v, weight_or_cost] : adj[u]){
            int candidate = dist[u] + weight_or_cost; // current distance from u + weight_or_cost

            cout<<" Relax edge "<<u <<" -> "<<v<<" | candidate = "<<candidate << " | current dist[" << v <<"] = ";

            if(dist[v] == INT_MAX){
                cout<<"INF";
            }else{
                cout<<dist[v];
            }

            // Relaxation and selecting the next min happens in this for loop by pushing to the heap.
            if(candidate < dist[v]){ // the discovered candidate edge is shorter than current known distance to candidate.
                dist[v] = candidate;
                min_heap.push({dist[v], v});

                cout<<" | UPDATED to "<< dist[v]<<endl;
            }else{
                cout<<" | NO UPDATE"<<endl;
            }
        }
    }

    cout<<endl<<"Final shortest distances from vertex "<<source<<":"<<endl;
    for(int v=1; v <= Vertices; v++){
        cout<<"Vertex "<< v <<": "<<dist[v]<<endl;
    }

    return 0;
}

/*
Output:
            Processing vertex 1, distance=0
            Relax edge 1 -> 2 | candidate = 1 | current dist[2] = INF | UPDATED to 1
            Relax edge 1 -> 3 | candidate = 5 | current dist[3] = INF | UPDATED to 5

            Processing vertex 2, distance=1
            Relax edge 2 -> 1 | candidate = 2 | current dist[1] = 0 | NO UPDATE
            Relax edge 2 -> 3 | candidate = 4 | current dist[3] = 5 | UPDATED to 4
            Relax edge 2 -> 4 | candidate = 11 | current dist[4] = INF | UPDATED to 11
            Relax edge 2 -> 5 | candidate = 9 | current dist[5] = INF | UPDATED to 9

            Processing vertex 3, distance=4
            Relax edge 3 -> 1 | candidate = 9 | current dist[1] = 0 | NO UPDATE
            Relax edge 3 -> 2 | candidate = 7 | current dist[2] = 1 | NO UPDATE
            Relax edge 3 -> 5 | candidate = 6 | current dist[5] = 9 | UPDATED to 6

            Processing vertex 5, distance=6
            Relax edge 5 -> 2 | candidate = 14 | current dist[2] = 1 | NO UPDATE
            Relax edge 5 -> 3 | candidate = 8 | current dist[3] = 4 | NO UPDATE
            Relax edge 5 -> 4 | candidate = 9 | current dist[4] = 11 | UPDATED to 9
            Relax edge 5 -> 6 | candidate = 13 | current dist[6] = INF | UPDATED to 13

            Processing vertex 4, distance=9
            Relax edge 4 -> 2 | candidate = 19 | current dist[2] = 1 | NO UPDATE
            Relax edge 4 -> 5 | candidate = 12 | current dist[5] = 6 | NO UPDATE
            Relax edge 4 -> 6 | candidate = 11 | current dist[6] = 13 | UPDATED to 11

            Processing vertex 6, distance=11
            Relax edge 6 -> 4 | candidate = 13 | current dist[4] = 9 | NO UPDATE
            Relax edge 6 -> 5 | candidate = 18 | current dist[5] = 6 | NO UPDATE

            Final shortest distances from vertex 1:
            Vertex 1: 0
            Vertex 2: 1
            Vertex 3: 4
            Vertex 4: 9
            Vertex 5: 6
            Vertex 6: 11


*/
