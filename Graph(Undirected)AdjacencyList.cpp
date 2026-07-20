#include<iostream>
#include<vector>
using namespace std;

#define MAX 10

class Graph{
	vector<int> adj[MAX];
	int vertices;
	
public:
	Graph(){
		vertices = 0;
	}
	void addVertex(){
		vertices++;
	}
	void addEdge(int v1, int v2){
		adj[v1].push_back(v2);
		adj[v2].push_back(v1);
	}
	bool isAdjacent(int v1, int v2){
		for(int i = 0; i < adj[v1].size(); i++){
			if(adj[v1][i] == v2)
			   return true;
		}
		return false;
	}
	  int findDegree(int v) {
        return adj[v].size();
    }

    // print neighbours
    void findNeighbours(int v) {
        cout << "Neighbours: ";
        for(int x : adj[v]) {
            cout << x << " ";
        }
    }
	void display(){
		for(int i = 0; i < vertices; i++){
			cout<< i << " -> ";
			for(int j = 0; j < adj[i].size(); j++){
				cout<< adj[i][j] << " ";
			}
			cout<< endl;
		}
	}
	// DFS (find path)
    bool DFS(int curr, int target, bool visited[]) {

        if(curr == target)
            return true;

        visited[curr] = true;

        for(int i = 0; i < adj[curr].size(); i++) {

            int neighbor = adj[curr][i];

            if(!visited[neighbor]) {
                if(DFS(neighbor, target, visited))
                    return true;
            }
        }

        return false;
    }

    bool findPath(int v1, int v2) {
        bool visited[MAX] = {false};
        return DFS(v1, v2, visited);
    }
};
int main() {
    Graph g;

    g.addVertex(); // 0
    g.addVertex(); // 1
    g.addVertex(); // 2
    g.addVertex(); // 3

    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(1, 3);

    cout << "Graph:\n";
    g.display();

    cout << "\nIs 0 adjacent to 1? " << g.isAdjacent(0,1);
    cout << "\nIs 0 adjacent to 2? " << g.isAdjacent(0,2);

    cout << "\nDegree of 1: " << g.findDegree(1);

    cout << "\nNeighbours of 1: ";
    g.findNeighbours(1);

    cout << "\nPath 0 to 2: " << g.findPath(0,2);

    return 0;
}


