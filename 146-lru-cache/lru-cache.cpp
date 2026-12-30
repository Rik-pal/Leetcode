#include <unordered_map>
using namespace std;

class LRUCache {
    struct Node {
        int key, val;
        Node* prev;
        Node* next;
        Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
    };

    int cap;
    unordered_map<int, Node*> cache;

    // dummy head and tail to avoid null checks
    Node* head;
    Node* tail;

    // remove node from list
    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // insert node right after head (most recent)
    void insert(Node* node) {
        node->prev = head;
        node->next = head->next;
        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int capacity) {
        cap = capacity;
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (cache.count(key) == 0) return -1;

        Node* node = cache[key];
        remove(node);      // move to front (most recently used)
        insert(node);
        return node->val;
    }

    void put(int key, int value) {
        if (cache.count(key)) {
            cache[key]->val = value;
            remove(cache[key]);
            insert(cache[key]);
            return;
        }

        Node* node = new Node(key, value);
        cache[key] = node;
        insert(node);

        if (cache.size() > cap) {
            Node* lru = tail->prev;   // least recently used
            remove(lru);
            cache.erase(lru->key);
            delete lru;
        }
    }
};