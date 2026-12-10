class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> result;
        if (!root) return result;

        stack<TreeNode*> st;
        st.push(root);

        while (!st.empty()) {
            TreeNode* node = st.top(); st.pop();
            result.push_back(node->val);

            if (node->left)  st.push(node->left);   // pushed first, popped last
            if (node->right) st.push(node->right);  // popped first
        }
        reverse(result.begin(), result.end());
        return result;
    }
};