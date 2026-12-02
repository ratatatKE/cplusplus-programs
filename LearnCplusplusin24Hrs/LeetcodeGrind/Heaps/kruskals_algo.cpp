#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;
/*
   The two main main components you need to memorize are:
   - sort edges by weight i.e. process the cheapest edges first.
   - disjoint set union : determine whether adding an edge would create a cycle.
*/


struct Edge {
   int u;
   int v;
   int weight;
};


class DSU{
public:
   DSU(int n){
       parent.resize(n);
       rank.resize(n, 0);


       // initialize each vertex to it's own set
       for(int i=0; i<n; i++){
           parent[i] = i; // each index at parent vector points to corresponding i
       }
   }


   // find the representative of a set. Note: path compression.
   int find(int baby_index){
       if( parent[baby_index] != baby_index){ // when it is not what we initialized
           // recursive loop, will end when baby index at parent[baby] == baby
           parent[baby_index] = find(parent[baby_index]);
       }


       return parent[baby_index];
   }


   // merge the sets u and v, return true if they were previously separate
   bool unite(int u, int v){
       int root_u = find(u);
       int root_v = find(v);


       // if already connected, adding this edge creates a cycle so return false
       if(root_u == root_v){
           return false;
       }


       // unite by rank
       if(rank[root_u] < rank[root_v]){
           parent[root_u] = root_v;
       }else if(rank[root_u] > rank[root_v]){
           parent[root_v] = root_u;
       }else{ // they are equal, pick any random, incrase it's rank and make it parent
           rank[root_u]++;
           parent[root_v] = root_u;
       }




       return true; // at the end return true
   }


private:
   vector<int> parent;
   vector<int> rank;
};


int main(){
   int n=7; // |vertices|


   //list of edges: from, to, cost/weight
   vector<Edge> edges =
   {
       {1, 2, 28},
       {1, 6, 10},
       {2, 3, 16},
       {2, 7, 14},
       {3, 4, 12},
       {4, 5, 22},
       {4, 7, 18},
       {5, 6, 25},
       {5, 7, 24}
   };


   // step 1: sort edges by ascending weight using custom sort func
   sort(edges.begin(), edges.end(), [](Edge& a, Edge& b){
       return a.weight < b.weight;
   });


   // step 2: initialize DSU.
   /*
       Potential error = off by one:
       You have 7 vertices, numbered 1 through 7, but your DSU is initialized to support indices 0 through 6.


       Inside unite():
           int root_u = find(u);  // find(2) -> valid
           int root_v = find(v);  // find(7) -> CRASH
   */
   // DSU dsu(n);
   DSU dsu(n+1);           // to avoid off-by-one
   int total_min_spanning_tree_weight=0;
   int edges_used =0;


   // step 3: Process edges from cheapest to most expensive
   for(const Edge& edge: edges){
       // only accept edges that can connect separate components.
       if(dsu.unite(edge.u, edge.v)){ // I can unite source and dest
           total_min_spanning_tree_weight +=edge.weight;
           edges_used++;


           cout<<edge.u<<" -- "<<edge.v<<" : "<<edge.weight<<endl;


           // a spanning tree with n vertices has n-1 edges. stop when we reach this threshold.
           if(edges_used == n-1){
               break;
           }
       }
   }




   // report whether we formed a ST or not, we did if edges_used reached threshold.
   if(edges_used == n-1){
       cout<<"MST weight="<<total_min_spanning_tree_weight<<endl;
   }else{
       cout<<"Original Graph disconnected, spanning tree not possible"<<endl;
   }


   return 0;
}


/*
Output:
   1 -- 6 : 10
   3 -- 4 : 12
   2 -- 7 : 14
   2 -- 3 : 16
   4 -- 5 : 22
   5 -- 6 : 25
   MST weight=99
*/

