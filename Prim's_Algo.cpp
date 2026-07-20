// ============================================================
//  PRIM'S ALGORITHM - Minimum Spanning Tree
// ============================================================
//
//  WHAT IS A MINIMUM SPANNING TREE (MST)
//  - A spanning tree connects ALL vertices of a graph
//  - "Minimum" means the total edge weight is as small as possible
//  - An MST has exactly (V - 1) edges, where V = number of vertices
//
//  HOW PRIM'S ALGORITHM WORKS:
//  1. Start from any vertex (we'll start from vertex 0)
//  2. Keep a "visited" array to track which vertices are in MST
//  3. Keep a "key" array — the minimum edge weight to reach each vertex
//  4. Repeat (V-1) times:
//       a. Pick the unvisited vertex with the smallest key value
//       b. Mark it as visited (add it to MST)
//       c. Update the key values of its unvisited neighbors
//
//  Think of it like: you're building a road network.
//  Always extend the network using the CHEAPEST available road.
//
// ============================================================

#include <iostream>
using namespace std;

// Number of vertices in the graph
#define V 5

// ---------------------------------------------------------
// Helper Function: Find the vertex with the minimum key value
// that has NOT been included in MST yet
// ---------------------------------------------------------
int minKey(int key[], bool inMST[]) {
    int min = 99999;       // Start with a very large value (acts as "infinity")
    int minIndex = -1;     // Will store the index of the minimum key vertex

    for (int v = 0 ; v < V ; v++) {
        // Only consider vertices not yet in MST
        // and whose key is smaller than current minimum
        if (inMST[v] == false && key[v] < min) {
            min = key[v];
            minIndex = v;
        }
    }

    return minIndex;
}

// ---------------------------------------------------------
// Main Function: Prim's Algorithm
// Input: adjacency matrix (graph[V][V])
// ---------------------------------------------------------
void primMST(int graph[V][V]) {

    // parent[i] = which vertex is the "parent" of vertex i in the MST
    // This helps us reconstruct which edges are in the MST
    int parent[V];

    // key[i] = minimum weight edge to connect vertex i to the MST
    // Start with infinity for all vertices
    int key[V];

    // inMST[i] = true means vertex i is already added to the MST
    bool inMST[V];

    // Step 1: Initialize all values
    for (int i = 0; i < V; i++) {
        key[i] = 99999;     // All keys = infinity (not reachable yet)
        inMST[i] = false;   // No vertex is in MST yet
        parent[i] = -1;     // No parent assigned yet
    }

    // Step 2: Start from vertex 0
    // Key of starting vertex = 0 (costs nothing to include the first vertex)
    key[0] = 0;
    parent[0] = -1;  // Root of MST has no parent

    // Step 3: Build the MST with (V - 1) edges
    for (int count = 0; count < V - 1; count++) {

        // Pick the unvisited vertex with the smallest key
        int u = minKey(key, inMST);

        // Mark it as part of the MST
        inMST[u] = true;

        // Step 4: Update keys of all unvisited neighbors of u
        for (int v = 0; v < V; v++) {

            // graph[u][v] != 0  ? there IS an edge between u and v
            // inMST[v] == false ? v is not yet in MST
            // graph[u][v] < key[v] ? this edge is cheaper than what we knew before

            if (graph[u][v] != 0 && inMST[v] == false && graph[u][v] < key[v]) {
                // Found a cheaper way to reach vertex v!
                parent[v] = u;           // u is now v's parent in MST
                key[v] = graph[u][v];    // Update minimum cost to reach v
            }
        }
    }

    // Step 5: Print the MST edges and total weight
    cout << "==============================" << endl;
    cout << "  PRIM'S MST RESULT" << endl;
    cout << "==============================" << endl;
    cout << "Edge \t\tWeight" << endl;
    cout << "------------------------------" << endl;

    int totalWeight = 0;

    for (int i = 1; i < V; i++) {
        // parent[i] -- i is the edge
        cout << parent[i] << " -- " << i << "\t\t" << graph[i][parent[i]] << endl;
        totalWeight += graph[i][parent[i]];
    }

    cout << "------------------------------" << endl;
    cout << "Total MST Weight: " << totalWeight << endl;
    cout << "==============================" << endl;
}

int main() {
    // Adjacency Matrix representation of the graph
    // graph[i][j] = weight of edge between vertex i and vertex j
    // graph[i][j] = 0 means no edge
    //
    //   Graph looks like this:
    //
    //       2       3
    //   0 ----- 1 ----- 2
    //   |  \    |  \    |
    //  6|   8\  5|  7\  |4
    //   |     \ |    \  |
    //   3 ----- 4 ----- (connected)
    //       9

    int graph[V][V] = {
        // 0   1   2   3   4
        {  0,  2,  0,  6,  0 },  // Vertex 0
        {  2,  0,  3,  8,  5 },  // Vertex 1
        {  0,  3,  0,  0,  7 },  // Vertex 2
        {  6,  8,  0,  0,  9 },  // Vertex 3
        {  0,  5,  7,  9,  0 }   // Vertex 4
    };

    // Run Prim's Algorithm
    primMST(graph);

    return 0;
}

// ============================================================
//  COMPLEXITY ANALYSIS
//  Time:  O(V^2) — because of the minKey loop inside the main loop
//  Space: O(V)   — for key[], parent[], inMST[] arrays
//
//  Prim's is GREAT for DENSE graphs (many edges)
// ============================================================
