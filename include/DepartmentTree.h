#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H

#include <string>
#include <vector>
using namespace std;

struct DepartmentNode {
    string name;
    DepartmentNode* parent;
    vector<DepartmentNode*> children;  

    DepartmentNode(const string& n, DepartmentNode* p) : name(n), parent(p) {}
  
    ~DepartmentNode() {
        for (size_t i = 0; i < children.size(); i++) delete children[i];
    }
};

class DepartmentTree {
public:
    DepartmentTree() : root(NULL) {}
    ~DepartmentTree() { delete root; }

    bool isEmpty() const { return root == NULL; }
    DepartmentNode* find(const string& name) const { return findIn(root, name); }
    bool add(const string& name, const string& parentName, string& reason);


    void loadFromFile(const string& dataDir);

    void addFromMenu();
    void searchFromMenu() const;
    void displaySearch(const string& name) const;  
    void displayHierarchy() const;                 
    void displayPreorder() const; 
    void displayPostorder() const;
    void displayLevelOrder() const;
    void displayStatistics() const;


private:
    DepartmentNode* root;
    static DepartmentNode* findIn(DepartmentNode* n, const string& name);
    static string indented(const DepartmentNode* n, int depth);
    static string preorder(const DepartmentNode* n);
    static string postorder(const DepartmentNode* n);
    static void countNodes(const DepartmentNode* n, int depth, int& total, int& leaves, int& height);

    DepartmentTree(const DepartmentTree&);
    DepartmentTree& operator=(const DepartmentTree&);
};

#endif
