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

    Node* get(Node* node, unordered_map<Node*, Node*> &map){

        if(map.find(node) != map.end()) return map[node];

        Node* clone = new Node(node->val);

        map[node] = clone;

        vector<Node*> nei;

        for(auto n: node->neighbors){
            nei.push_back(get(n,map));
        }

        clone->neighbors = nei;

        return clone;

    }

    Node* cloneGraph(Node* node) {
        
        if(node == NULL) return node;

        if(node->neighbors.size()==0){
            Node* clone = new Node(node->val);
            return clone;
        }

        
        unordered_map<Node*,Node*> map;
        return get(node,map);
        
    }
};
