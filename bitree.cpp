#include<cstdio>
#include<algorithm>
#include<vector>
#include<array>
#include<string>
#include <unordered_map>
#include<unordered_set>
#include<queue>
using namespace std;


 struct TreeNode {
    int val;
    TreeNode *left;
     TreeNode *right;
     TreeNode() : val(0), left(nullptr), right(nullptr) {}
     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 };

class Solution {
public:

    int check(TreeNode*node){
        if (node == nullptr) return 0;
        if(node->left==nullptr&&node->right==nullptr)return node->val;
        int leftval=0;
        int rightval=0;
        leftval=check(node->left);
        rightval=check(node->right);

        return node->val+leftval+rightval;
    }
    bool checkTree(TreeNode* root) {
        return check(root->left)+check(root->right);
    }
};
/*
给你一个二维整数数组 descriptions ，其中 descriptions[i] = [parenti, childi, isLefti] 表示 parenti 是 childi 在 二叉树 中的 父节点，二叉树中各节点的值 互不相同 。此外：

如果 isLefti == 1 ，那么 childi 就是 parenti 的左子节点。
如果 isLefti == 0 ，那么 childi 就是 parenti 的右子节点。
请你根据 descriptions 的描述来构造二叉树并返回其 根节点 。

测试用例会保证可以构造出 有效 的二叉树。
*/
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
    TreeNode* createBinaryTree(vector<vector<int>>& descriptions) {
        unordered_map <int,TreeNode*> unmap;
        // unordered_set<pair<int,int>> unset;
        unordered_set<int> unset1;
        unordered_set<int> unset2;
        if(descriptions.empty())return nullptr;
        for(auto&description:descriptions){
            TreeNode*node;
            TreeNode*nextnode;
            if(unmap.find(description[0])==unmap.end()){
                node=new TreeNode;
                unmap[description[0]]=node;
            }
            else{
                node=unmap[description[0]];
            }
            if(unmap.find(description[1])==unmap.end()){
                nextnode=new TreeNode;
                unmap[description[1]]=nextnode;
            }
            else{
                nextnode=unmap[description[1]];
            }
            
            if(description[2]==1){
                node->left=nextnode;
                node->val=description[0];
                nextnode->val=description[1];
            }
            else{
                node->right=nextnode;
                node->val=description[0];
                nextnode->val=description[1];
            }
            unset1.insert(description[0]);
            unset2.insert(description[1]);
        }
        for(auto &set:unset1){
            if(unset2.find(set)==unset2.end())return unmap[set];
        }
        return nullptr;
    }
};

/*
给定一个二叉树的 root ，返回 最长的路径的长度 ，
这个路径中的 每个节点具有相同值 。 这条路径可以经过也可以不经过根节点。
两个节点之间的路径长度 由它们之间的边数表示。
*/

class Solution {
public:
    int maxPath = 0;

    int longestUnivaluePath(TreeNode* root) {
        if (!root) return 0;
        dfs(root);
        return maxPath;
    }

    // 函数返回：从当前节点出发，向下延伸的【单边】最长相同值路径长度
    int dfs(TreeNode* node) {
        if (!node) return 0;

        // 递归获取左右子树提供的单边长度
        int leftLen = dfs(node->left);
        int rightLen = dfs(node->right);

        int leftArrow = 0, rightArrow = 0;

        // 如果当前节点和左孩子值相同，可以延长路径
        if (node->left && node->left->val == node->val) {
            leftArrow = leftLen + 1;
        }

        // 如果当前节点和右孩子值相同，可以延长路径
        if (node->right && node->right->val == node->val) {
            rightArrow = rightLen + 1;
        }

        // 经过当前节点的路径是左、右两边长度之和，尝试更新全局最大值
        maxPath = max(maxPath, leftArrow + rightArrow);

        // 返回给父节点：父节点只能从当前节点的左边或右边选一条最长的路走
        return max(leftArrow, rightArrow);
    }
};