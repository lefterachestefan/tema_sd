#include <sstream>
#include <string>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Codec {
	TreeNode* insert(TreeNode* root, int val) {
		if (!root) {
			return new TreeNode(val);
		}
		if (val < root->val) {
			root->left = insert(root->left, val);
		} else {
			root->right = insert(root->right, val);
		}
		return root;
	}

	void preorder(TreeNode* root, std::stringstream& ss) {
		if (!root) {
			return;
		}
		ss << root->val << " ";
		preorder(root->left, ss);
		preorder(root->right, ss);
	}

   public:
	std::string serialize(TreeNode* root) {
		std::stringstream ss;
		preorder(root, ss);
		return ss.str();
	}

	TreeNode* deserialize(std::string data) {
		std::stringstream ss(data);
		TreeNode* root = nullptr;
		int val;
		while (ss >> val) {
			root = insert(root, val);
		}
		return root;
	}
};
