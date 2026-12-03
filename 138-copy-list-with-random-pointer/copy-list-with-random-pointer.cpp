/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;

        unordered_map<Node*, Node*> copies;
        // Pass 1: create all clones
        for (Node* cur = head; cur; cur = cur->next) {
            copies[cur] = new Node(cur->val);
        }
        // Pass 2: wire up next and random
        for (Node* cur = head; cur; cur = cur->next) {
            copies[cur]->next   = copies[cur->next];     // nullptr maps to... 
            copies[cur]->random = copies[cur->random];
        }
        return copies[head];
    }
};