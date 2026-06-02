#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

struct Node {
	int val;
	Node *left = nullptr, *right = nullptr;
	Node(int v) : val(v) {}
};

class BST {
	Node* root = nullptr;
	Node* insert(Node* node, const int x) {
		if (!node) {
			return new Node(x);
		}
		if (x < node->val) {
			node->left = insert(node->left, x);
		} else if (x > node->val) {
			node->right = insert(node->right, x);
		}
		return node;
	}
	Node* erase(Node* node, const int x) {
		if (!node) {
			return nullptr;
		}
		if (x < node->val) {
			node->left = erase(node->left, x);
		} else if (x > node->val) {
			node->right = erase(node->right, x);
		} else {
			if (!node->left) {
				Node* t = node->right;
				delete node;
				return t;
			}
			if (!node->right) {
				Node* t = node->left;
				delete node;
				return t;
			}
			Node* m = node->right;
			while (m->left) {
				m = m->left;
			}
			node->val = m->val;
			node->right = erase(node->right, m->val);
		}
		return node;
	}
	[[nodiscard]] bool exists(Node* node, const int x) const {
		if (!node) {
			return false;
		}
		if (node->val == x) {
			return true;
		}
		return x < node->val ? exists(node->left, x) : exists(node->right, x);
	}

	void clear(Node* node) {
		if (!node) {
			return;
		}
		clear(node->left);
		clear(node->right);
		delete node;
	}

   public:
	~BST() { clear(root); }

	void construct(std::vector<int> v) {
		clear(root);
		root = nullptr;
		std::shuffle(v.begin(), v.end(), std::mt19937(std::random_device()()));
		for (int x : v) {
			insert(x);
		}
	}

	void insert(const int x) { root = insert(root, x); }
	void erase(const int x) { root = erase(root, x); }
	[[nodiscard]] bool exists(const int x) { return exists(root, x); }

	// -1 daca nu e, mi-a fost lene de optional
	[[nodiscard]] int predecessor(const int x) {
		Node *curr = root, *res = nullptr;
		while (curr) {
			if (curr->val < x) {
				res = curr;
				curr = curr->right;
			} else {
				curr = curr->left;
			}
		}
		return res ? res->val : -1;
	}

	[[nodiscard]] int successor(const int x) {
		Node *curr = root, *res = nullptr;
		while (curr) {
			if (curr->val > x) {
				res = curr;
				curr = curr->left;
			} else {
				curr = curr->right;
			}
		}
		return res ? res->val : -1;
	}
};

int main() {
	BST tree;
	std::vector<int> vals = {3, 9, 6, 7};
	tree.construct(vals);

	std::cout << "avem 7: " << (tree.exists(7) ? "da" : "na") << '\n';
}
