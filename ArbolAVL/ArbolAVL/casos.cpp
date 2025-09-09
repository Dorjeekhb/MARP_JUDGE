/*@ <authors>
 *
 * Nombre, apellidos y usuario del juez (TAISXXX) de los autores de la solución.
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>

using namespace std;

//#include "..."  // propios o los de las estructuras de datos de clase

/*@ <answer>


El coste es O(N),Ns el número de nodos del árbol, ya que la construcción, el inorder y el cálculo de altura recorren el árbol un número constante de veces (N).

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct Node {
    string value;
    Node* left;
    Node* right;
    Node(string v) : value(v), left(nullptr), right(nullptr) {}
};

Node* build(const string& s, int& pos) {
    if (pos >= s.size()) return nullptr;
    if (s[pos] == '.') {
        ++pos;
        return nullptr;
    }
    if (s[pos] != '(') return nullptr;
    ++pos;
    Node* left = build(s, pos);
    string val;
    while (pos < s.size() && s[pos] != '(' && s[pos] != '.' && s[pos] != ')') {
        val += s[pos];
        ++pos;
    }
    Node* node = new Node(val);
    node->left = left;
    node->right = build(s, pos);
    if (pos < s.size() && s[pos] == ')') ++pos;
    return node;
}

void delete_tree(Node* node) {
    if (node) {
        delete_tree(node->left);
        delete_tree(node->right);
        delete node;
    }
}

void inorder(Node* node, vector<string>& v) {
    if (node) {
        inorder(node->left, v);
        v.push_back(node->value);
        inorder(node->right, v);
    }
}

bool is_BST(const vector<string>& vals, char type) {
    for (size_t i = 1; i < vals.size(); ++i) {
        if (type == 'N') {
            if (stoi(vals[i - 1]) >= stoi(vals[i])) return false;
        }
        else {
            if (vals[i - 1] >= vals[i]) return false;
        }
    }
    return true;
}

int get_height(Node* node, bool& bal) {
    if (!node) return 0;
    int h_l = get_height(node->left, bal);
    int h_r = get_height(node->right, bal);
    if (abs(h_l - h_r) > 1) bal = false;
    return 1 + max(h_l, h_r);
}

void resuelveCaso() {
    char type;
    cin >> type;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string desc;
    getline(cin, desc);
    string s;
    for (char c : desc) if (c != ' ') s += c;
    int pos = 0;
    Node* root = build(s, pos);
    vector<string> vals;
    inorder(root, vals);
    bool bst = is_BST(vals, type);
    bool bal = true;
    get_height(root, bal);
    bool is_avl = bst && bal;
    cout << (is_avl ? "SI" : "NO") << endl;
    delete_tree(root);
}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
    // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    if (!in.is_open())
        std::cout << "Error: no se ha podido abrir el archivo de entrada." << std::endl;
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    // Leer casos hasta el final de la entrada
    while (cin >> ws, !cin.eof()) {
        resuelveCaso();
    }

#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    std::cout << "Pulsa Intro para salir..." << std::flush;
    std::cin.get();
#endif

    return 0;
}