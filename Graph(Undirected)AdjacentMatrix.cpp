#include<iostream>
using namespace std;

#define MAX 10

class graph{
	int matrix[MAX][MAX];
	int vertices;
	
public:
	graph(){
		vertices = 0;
		for(int i = 0; i < MAX; i++)
		for(int j = 0; j < MAX; j++)
		matrix[i][j] = 0;
	}
	void addVertices(){
		vertices++;
	}
	void addEdge(int v1, int v2){
		matrix[v1][v2] = 1;
		matrix[v2][v1] = 1;  //graph is undirected 
	}
	void removeEdge(int v1, int v2){
		matrix[v1][v2] = 0;
		matrix[v2][v1] = 0;
	}
	bool isAdjacent(int v1, int v2){
		return matrix[v1][v2] == 1;
	}
	int findDegree(int v){    //vertex index
		int count = 0;
		for(int i = 0; i < vertices; i++)
		   if(matrix[v][i] == 1)   //is v conncted to i ??
		       count++;
		return count;	
	}
	void findNeighbours(int v){
		cout<<" Neighbours: ";
		for(int i = 0; i < vertices; i++)
		   if(matrix[v][i] == 1)
		     cout<< i << " ";
	}
	void display(){
		for(int i = 0; i < vertices; i++){
			for(int j = 0; j < vertices; j++){
			   cout << matrix[i][j] << " ";
		}
		cout<<endl;
	  }
	}
	//find path using DFS(depth first search)
	bool DFS(int curr, int target, bool visited[]){
		if(curr == target)
		  return true;
		  
		visited[curr] =  true;
		for(int  i = 0; i < vertices; i++){
			if(matrix[curr][i] == 1 && !visited[i]){
				if(DFS(i, target, visited)){
					 return true;
				}
			}
		}
		return false;
	}
	bool findPath(int v1, int v2){
		bool visited[MAX] = {false};    //no vertes visited yet
		return DFS(v1, v2, visited);
	}
};
int main() {
    graph g;

    // Add vertices (0,1,2,3)
    g.addVertices(); // 0
    g.addVertices(); // 1
    g.addVertices(); // 2
    g.addVertices(); // 3

    // Add edges
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(1, 3);

    // Display graph
    cout << "Adjacency Matrix:\n";
    g.display();

    // Check adjacency
    cout << "\nIs 0 adjacent to 1? " << g.isAdjacent(0,1);
    cout << "\nIs 0 adjacent to 2? " << g.isAdjacent(0,2);

    // Find degree
    cout << "\nDegree of vertex 1: " << g.findDegree(1);

    // Find neighbours
    cout << "\nNeighbours of vertex 1: ";
    g.findNeighbours(1);
    cout << endl;

    // Check path
    cout << "\nPath between 0 and 2: " << g.findPath(0,2);

    return 0;
}
 	
 
