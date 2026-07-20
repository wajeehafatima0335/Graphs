// ============================================================
//  KRUSKAL'S ALGORITHM - Minimum Spanning Tree
// ============================================================
//
//  HOW KRUSKAL'S ALGORITHM WORKS:
//  1. List ALL edges of the graph
//  2. Sort them by weight (smallest first)
//  3. Go through each edge one by one:
//       - If adding this edge does NOT create a cycle -> add it to MST
//       - If it WOULD create a cycle -> skip it
//  4. Stop when you have (V - 1) edges in your MST
//
//  KEY CONCEPT: "Union-Find" (also called Disjoint Set Union / DSU)
//  ---------------------------------------------------------------
//  We use Union-Find to detect cycles efficiently.
//  Think of it like groups/teams:
//  - Each vertex starts in its own group (its own set)
//  - When we add an edge (u, v), we MERGE the groups of u and v
//  - If u and v are ALREADY in the same group ? adding the edge makes a CYCLE!
//
//  So before adding an edge, we just ask:
//  "Are u and v in the same group?"
//  YES -> skip (cycle!)
//  NO  -> add the edge, merge their groups
//
// ============================================================

#include <iostream>
#include <algorithm>   // For sort()
using namespace std;

// Number of vertices and edges
#define V 4
#define MAX_EDGES 10

// ---------------------------------------------------------
// Structure to represent an Edge
// ---------------------------------------------------------
struct Edge {
    int src;     // Source vertex
    int dest;    // Destination vertex
    int weight;  // Weight of the edge
};

// ---------------------------------------------------------
// Union-Find: Find the "root" (representative) of a vertex's group
// Uses PATH COMPRESSION — makes future finds faster
// ---------------------------------------------------------
int find(int parent[], int i) {
    // If i is the root of its own group, return i
    if (parent[i] == i)
        return i;

    // Otherwise, find the root of i's group
    // (and compress the path while we're at it)
    return find(parent, parent[i]);
}

// ---------------------------------------------------------
// Union-Find: Merge two groups together
// ---------------------------------------------------------
void unionSets(int parent[], int rank[], int x, int y) {
    int rootX = find(parent, x);  // Root of x's group
    int rootY = find(parent, y);  // Root of y's group

    // Attach the smaller tree under the larger tree (Union by Rank)
    // This keeps the tree flat and efficient
    if (rank[rootX] < rank[rootY]) {
        parent[rootX] = rootY;  // rootX goes under rootY
    }
    else if (rank[rootX] > rank[rootY]) {
        parent[rootY] = rootX;  // rootY goes under rootX
    }
    else {
        // Same rank: pick either, then increase the other's rank
        parent[rootY] = rootX;
        rank[rootX]++;
    }
}

// ---------------------------------------------------------
// Comparator function for sort()
// We want edges sorted from SMALLEST weight to LARGEST
// ---------------------------------------------------------
bool compareEdges(Edge a, Edge b) {
    return a.weight < b.weight;
}

// ---------------------------------------------------------
// Main Function: Kruskal's Algorithm
// ---------------------------------------------------------
void kruskalMST(Edge edges[], int edgeCount) {

    // Arrays for Union-Find
    int parent[V];   // parent[i] = parent of vertex i
    int rank[V];     // rank[i]   = height of tree rooted at i (for efficiency)

    // Step 1: Initialize Union-Find
    // Every vertex is its own root, rank = 0
    for (int i = 0; i < V; i++) {
        parent[i] = i;   // Each vertex is its own group
        rank[i] = 0;     // All groups start at rank 0
    }

    // Step 2: Sort all edges by weight (ascending)
    sort(edges, edges + edgeCount, compareEdges);

    // MST result storage
    Edge mstEdges[V - 1];   // MST will have exactly V-1 edges
    int mstCount = 0;       // How many edges are in MST so far
    int totalWeight = 0;    // Total weight of MST

    // Step 3: Go through sorted edges and build MST
    for (int i = 0; i < edgeCount && mstCount < V - 1; i++) {

        int u = edges[i].src;
        int v = edges[i].dest;
        int w = edges[i].weight;

        // Find the roots of u and v
        int rootU = find(parent, u);
        int rootV = find(parent, v);

        // Are they in DIFFERENT groups?
        if (rootU != rootV) {
            // YES -> Adding this edge won't create a cycle!
            // Add it to MST
            mstEdges[mstCount] = edges[i];
            mstCount++;
            totalWeight += w;

            // Merge the two groups
            unionSets(parent, rank, rootU, rootV);

            cout << "[Added]  Edge " << u << " -- " << v
                 << " (Weight: " << w << ")" << endl;
        }
        else {
            // NO -> Same group = cycle! Skip this edge
            cout << "[Skipped] Edge " << u << " -- " << v
                 << " (Weight: " << w << ") ? would create a cycle" << endl;
        }
    }

    // Step 4: Print the final MST
    cout << endl;
    cout << "==============================" << endl;
    cout << "  KRUSKAL'S MST RESULT" << endl;
    cout << "==============================" << endl;
    cout << "Edge \t\tWeight" << endl;
    cout << "------------------------------" << endl;

    for (int i = 0; i < mstCount; i++) {
        cout << mstEdges[i].src << " -- " << mstEdges[i].dest
             << "\t\t" << mstEdges[i].weight << endl;
    }

    cout << "------------------------------" << endl;
    cout << "Total MST Weight: " << totalWeight << endl;
    cout << "==============================" << endl;
}

int main() {
    // Define all edges of the graph manually
    // Format: { source, destination, weight }
    //
    //   Graph looks like this:
    //
    //        10
    //    0 ------ 1
    //    |  \     |
    //   6|   5\  15|
    //    |     \  |
    //    2 ------ 3
    //        4

    Edge edges[] = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };

    int edgeCount = 5;  // Total number of edges

    cout << "Processing edges in sorted order:" << endl;
    cout << "------------------------------" << endl;

    kruskalMST(edges, edgeCount);

    return 0;
}

// ============================================================
//  COMPLEXITY ANALYSIS
//  Sorting edges: O(E log E)
//  Union-Find operations: nearly O(1) each (with path compression + rank)
//  Overall Time: O(E log E)
//
//  Kruskal's is GREAT for SPARSE graphs (fewer edges)
//
//  KEY DIFFERENCE vs PRIM'S:
//  - Prim's grows the MST from a single starting vertex
//  - Kruskal's picks globally cheapest edges and avoids cycles
//  - Both always produce the same total MST weight (may differ in edge choice
//    if there are equal-weight edges)
// ============================================================
