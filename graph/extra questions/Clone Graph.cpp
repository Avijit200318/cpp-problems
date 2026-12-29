// Clone Graph

// Given a reference of a node in a connected undirected graph.

// Return a deep copy (clone) of the graph.

// Each node in the graph contains a value (int) and a list (List[Node]) of its neighbors.

// class Node {
//     public int val;
//     public List<Node> neighbors;
// }
 

// Test case format:

// For simplicity, each node's value is the same as the node's index (1-indexed). For example, the first node with val == 1, the second node with val == 2, and so on. The graph is represented in the test case using an adjacency list.

// An adjacency list is a collection of unordered lists used to represent a finite graph. Each list describes the set of neighbors of a node in the graph.

// The given node will always be the first node with val = 1. You must return the copy of the given node as a reference to the cloned graph.

 

// Example 1:


// Input: adjList = [[2,4],[1,3],[2,4],[1,3]]
// Output: [[2,4],[1,3],[2,4],[1,3]]
// Explanation: There are 4 nodes in the graph.
// 1st node (val = 1)'s neighbors are 2nd node (val = 2) and 4th node (val = 4).
// 2nd node (val = 2)'s neighbors are 1st node (val = 1) and 3rd node (val = 3).
// 3rd node (val = 3)'s neighbors are 2nd node (val = 2) and 4th node (val = 4).
// 4th node (val = 4)'s neighbors are 1st node (val = 1) and 3rd node (val = 3).



// *** start***

/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:
    Node* dfs(Node* original, unordered_map<Node*, Node*>& mpp){
        // check we creaetd a copy previously or not
        if(mpp.find(original) != mpp.end()) return mpp[original];

        // if not then create a copy
        Node* newNode = new Node(original->val);
        // after creating newNode we need to add that into map
        mpp[original] = newNode;

        for(auto it : original->neighbors){
            Node* child = dfs(it, mpp);
            // dfs will handle child creation and chcking condition

            // after child is created we need to add that into newNode's neighbors
            newNode->neighbors.push_back(child);
        }

        return newNode;
    }

    Node* cloneGraph(Node* node) {
        // we can't use normal visit array. becasuse if we already created original node's copy then we can't create one and we have to return that copy.

        unordered_map<Node*, Node*> mpp;
        // {original node, copy of original node}

        if(node == nullptr) return node;

        
        // we traverse using dfs becasue it is recursion based and code will be small
        Node * a = dfs(node, mpp);
        
        return a;
    }
};