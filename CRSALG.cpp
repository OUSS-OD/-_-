#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>
#include <cmath>

using namespace std;

/* Node of the expression tree */
struct Node {
    string value;      // operator or number
    Node* left;
    Node* right;

    Node(string v) : value(v), left(nullptr), right(nullptr) {}
};

class Parser {
private:
    string expr;
    size_t pos;

    void skipSpaces() {
        while (pos < expr.size() && isspace(expr[pos])) pos++;
    }

    bool match(char c) {
        skipSpaces();
        if (pos < expr.size() && expr[pos] == c) {
            pos++;
            return true;
        }
        return false;
    }

    /* Handles + and - */
    Node* parseExpression() {
        Node* node = parseTerm();
        while (true) {
            if (match('+')) {
                Node* parent = new Node("+");
                parent->left = node;
                parent->right = parseTerm();
                node = parent;
            }
            else if (match('-')) {
                Node* parent = new Node("-");
                parent->left = node;
                parent->right = parseTerm();
                node = parent;
            }
            else break;
        }
        return node;
    }

    /* Handles * and / */
    Node* parseTerm() {
        Node* node = parseFactor();
        while (true) {
            if (match('*')) {
                Node* parent = new Node("*");
                parent->left = node;
                parent->right = parseFactor();
                node = parent;
            }
            else if (match('/')) {
                Node* parent = new Node("/");
                parent->left = node;
                parent->right = parseFactor();
                node = parent;
            }
            else break;
        }
        return node;
    }

    /* Handles ^ */
    Node* parseFactor() {
        Node* node = parsePrimary();
        if (match('^')) {
            Node* parent = new Node("^");
            parent->left = node;
            parent->right = parseFactor();
            return parent;
        }
        return node;
    }

    /* Handles numbers, parentheses and unary minus */
    Node* parsePrimary() {
        skipSpaces();

        if (match('-')) {                  // unary minus
            Node* node = new Node("u-");
            node->left = parsePrimary();
            return node;
        }

        if (match('(')) {                  // parentheses
            Node* node = parseExpression();
            if (!match(')')) throw runtime_error("Error: missing ')'");
            return node;
        }

        if (isdigit(expr[pos])) {           // number
            string num;
            while (pos < expr.size() && isdigit(expr[pos]))
                num += expr[pos++];
            return new Node(num);
        }

        throw runtime_error("Error: invalid character");
    }

public:
    Parser(string s) : expr(s), pos(0) {}

    Node* parse() {
        Node* root = parseExpression();
        skipSpaces();
        if (pos != expr.size())
            throw runtime_error("Error: syntax error");
        return root;
    }
};

/* Recursive evaluation of the expression tree */
int evaluate(Node* node) {
    if (!node->left && !node->right)
        return stoi(node->value);

    if (node->value == "u-")
        return -evaluate(node->left);

    int a = evaluate(node->left);
    int b = evaluate(node->right);

    if (node->value == "+") return a + b;
    if (node->value == "-") return a - b;
    if (node->value == "*") return a * b;
    if (node->value == "/") {
        if (b == 0) throw runtime_error("Error: division by zero");
        return a / b;
    }
    if (node->value == "^") return (int)pow(a, b);

    throw runtime_error("Error: unknown operator");
}

/* Tree traversals */
void printInfix(Node* node) {
    if (!node) return;
    if (node->left && node->right) cout << "(";
    printInfix(node->left);
    cout << node->value;
    printInfix(node->right);
    if (node->left && node->right) cout << ")";
}

void printPrefix(Node* node) {
    if (!node) return;
    cout << node->value << " ";
    printPrefix(node->left);
    printPrefix(node->right);
}

void printPostfix(Node* node) {
    if (!node) return;
    printPostfix(node->left);
    printPostfix(node->right);
    cout << node->value << " ";
}

/* Text visualization of the expression tree */
void printTree(Node* node, int depth = 0) {
    if (!node) return;
    for (int i = 0; i < depth; i++) cout << "  ";
    cout << node->value << endl;
    printTree(node->left, depth + 1);
    printTree(node->right, depth + 1);
}

int main() {
    try {
        cout << "Enter arithmetic expression:\n";
        string input;
        getline(cin, input);

        Parser parser(input);
        Node* root = parser.parse();

        cout << "\nExpression tree:\n";
        printTree(root);

        cout << "\nValue: " << evaluate(root) << endl;

        cout << "\nInfix: ";
        printInfix(root);

        cout << "\nPrefix: ";
        printPrefix(root);

        cout << "\nPostfix: ";
        printPostfix(root);
        cout << endl;
    }
    catch (exception& e) {
        cout << e.what() << endl;
    }

    return 0;
}
