/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    void rec(TreeNode* root,stack<TreeNode*>& st){
        if(root == NULL)return;
        rec(root->right,st);
        st.push(root);
        rec(root->left,st);
    }
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        rec(root,st);
        if (k > st.size()) return -1; 
        for(int i=1;i<k;i++){
            st.pop();
        }
        return st.top()->val;
        
    }
};