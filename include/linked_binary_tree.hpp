#pragma once
#include <vector>
#include <queue>
#include <utility>

template <typename E>
class LinkedBinaryTree{
protected:
    class Node {
    public:
        E elem;
        Node* parent;
        Node* left;
        Node* right;
        explicit Node(const E& e=E()) : elem(e), parent(nullptr), left(nullptr), right(nullptr) {}
    };
protected:
    Node* rt{nullptr};
    int sz{0};
public:
    class Position {
    private:
        Node* node;
    public:
        Position(Node* nd=nullptr): node{nd} {}
        bool operator==(Position other) const{ return node==other.node; }
        bool operator!=(Position other) const{ return node!=other.node; }
        bool is_null() const{ return node==nullptr; }
        bool is_root() const{ return node && node->parent==nullptr; }
        bool is_external() const{ return node && node->left==nullptr && node->right==nullptr; }
        E& element(){ return node->elem; }
        const E& element() const{ return node->elem; }
        Position parent() const{ return node? Position(node->parent): Position(nullptr); }
        Position left() const{ return node? Position(node->left): Position(nullptr); }
        Position right() const{ return node? Position(node->right): Position(nullptr); }
        std::vector<Position> children() const{
            std::vector<Position> v;
            if (node && node->left) v.emplace_back(node->left);
            if (node && node->right) v.emplace_back(node->right);
            return v;
        }
        int num_children() const{
            int c=0;
            if (node && node->left) ++c;
            if (node && node->right) ++c;
            return c;
        }
        friend class LinkedBinaryTree;
    };
    LinkedBinaryTree() = default;
    int size() const{ return sz; }
    bool empty() const{ return sz==0; }
    Position root() const{ return Position(rt); }
    std::vector<Position> positions() const{
        std::vector<Position> v;
        preorder(rt,v);
        return v;
    }
    void add_root(const E& e=E()){
        if (!rt) { rt = new Node(e); sz = 1; }
        else rt->elem = e;
    }
    void add_left(Position p, const E& e){
        if (p.node && p.node->left==nullptr) { p.node->left = new Node(e); p.node->left->parent = p.node; ++sz; }
    }
    void add_right(Position p, const E& e){
        if (p.node && p.node->right==nullptr) { p.node->right = new Node(e); p.node->right->parent = p.node; ++sz; }
    }
    void erase(Position p){
        Node* z = p.node;
        if (!z) return;
        if (z->left && z->right) {
            Node* y = z->right;
            while (y->left) y = y->left;
            z->elem = y->elem;
            erase(Position(y));
            return;
        }
        Node* child = z->left ? z->left : z->right;
        if (child) child->parent = z->parent;
        if (!z->parent) rt = child;
        else if (z->parent->left==z) z->parent->left = child;
        else z->parent->right = child;
        delete z;
        --sz;
    }
    void attach(Position p, LinkedBinaryTree& left, LinkedBinaryTree& right){
        if (!p.node) return;
        if (p.node->left || p.node->right) return;
        if (left.rt) { p.node->left = left.rt; left.rt->parent = p.node; sz += left.sz; left.rt=nullptr; left.sz=0; }
        if (right.rt){ p.node->right= right.rt; right.rt->parent= p.node; sz += right.sz; right.rt=nullptr; right.sz=0; }
    }
private:
    void tear_down(Node* nd){
        if (!nd) return;
        tear_down(nd->left);
        tear_down(nd->right);
        delete nd;
    }
    static Node* clone(Node* model, Node* parent=nullptr){
        if (!model) return nullptr;
        Node* n = new Node(model->elem);
        n->parent = parent;
        n->left = clone(model->left, n);
        n->right = clone(model->right, n);
        return n;
    }
    void preorder(Node* n, std::vector<Position>& v) const{
        if (!n) return;
        v.emplace_back(n);
        preorder(n->left,v);
        preorder(n->right,v);
    }
public:
    ~LinkedBinaryTree(){ tear_down(rt); rt=nullptr; sz=0; }
    LinkedBinaryTree(const LinkedBinaryTree& other){
        rt = clone(other.rt,nullptr);
        sz = other.sz;
    }
    LinkedBinaryTree& operator=(const LinkedBinaryTree& other){
        if (this==&other) return *this;
        tear_down(rt);
        rt = clone(other.rt,nullptr);
        sz = other.sz;
        return *this;
    }
    LinkedBinaryTree(LinkedBinaryTree&& other){
        rt = other.rt;
        sz = other.sz;
        other.rt = nullptr;
        other.sz = 0;
    }
    LinkedBinaryTree& operator=(LinkedBinaryTree&& other){
        if (this==&other) return *this;
        tear_down(rt);
        rt = other.rt;
        sz = other.sz;
        other.rt = nullptr;
        other.sz = 0;
        return *this;
    }
private:
    int count_left_leaves_rec(Node* x, bool is_left) const{
        if (!x) return 0;
        if (!x->left && !x->right) return is_left ? 1 : 0;
        return count_left_leaves_rec(x->left,true) + count_left_leaves_rec(x->right,false);
    }
public:
    int count_left_leaves() const{
        return count_left_leaves_rec(rt,false);
    }
    int count_left_leaves_bfs() const {
        if (!rt) return 0;
        std::queue<std::pair<Node*,bool>> q;
        q.push({rt,false});
        int c=0;
        while(!q.empty()){
            auto cur = q.front(); q.pop();
            Node* u = cur.first;
            bool is_left = cur.second;
            if (!u->left && !u->right) { if (is_left) ++c; }
            else {
                if (u->left) q.push({u->left,true});
                if (u->right) q.push({u->right,false});
            }
        }
        return c;
    }
};
