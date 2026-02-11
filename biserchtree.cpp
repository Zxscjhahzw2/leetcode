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
    TreeNode* searchBST(TreeNode* root, int val) {
        if(root==nullptr)return nullptr;
        if(val>root->val){
            root=root->right;
        }
        else if(val<root->val){root=root->left;}
        else if(val==root->val)return root;
        return searchBST(root,val);

    }
};

/*
给定二叉搜索树（BST）的根节点 root 和要插入树中的值 value ，
将值插入二叉搜索树。 返回插入后二叉搜索树的根节点。 输入数据 保证 ，
新值和原始二叉搜索树中的任意节点值都不同。
注意，可能存在多种有效的插入方式，只要树在插入后仍保持为二叉搜索树即可。
 你可以返回 任意有效的结果 。
*/
class Solution {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        TreeNode *node=root;
        if(node==nullptr){
            return nullptr;
        }
        if(val>node->val){
           if(insertIntoBST(node->right,val)==nullptr){
                TreeNode *findnode=new TreeNode;
                node->right=findnode;
                findnode->val=val;
           }  
        }
        if(val<node->val){
           if(insertIntoBST(node->left,val)==nullptr){
                TreeNode *findnode=new TreeNode;
                node->left=findnode;
                findnode->val=val;
           }  
        }
        return root;
    }
};
class Solution {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        // 1. 基准情况：如果当前位置是空的，说明找到了插入点，直接创建并返回新节点
        if (root == nullptr) {
            return new TreeNode(val);
        }

        // 2. 递归查找插入位置
        if (val > root->val) {
            // 如果 val 大，往右走，并将右子树更新为“插入后的右子树”
            root->right = insertIntoBST(root->right, val);
        } else {
            // 如果 val 小，往左走，并将左子树更新为“插入后的左子树”
            root->left = insertIntoBST(root->left, val);
        }

        // 3. 返回当前的 root（它现在已经连好了新插入的节点）
        return root;
    }
};

/*
给定一个二叉搜索树的根节点 root 和一个值 key，
删除二叉搜索树中的 key 对应的节点，并保证二叉搜索树的性质不变。
返回二叉搜索树（有可能被更新）的根节点的引用。
一般来说，删除节点可分为两个步骤：
首先找到需要删除的节点；
如果找到了，删除它。
*/

class Solution {
public:
    TreeNode* deleteNode(TreeNode* root, int key) {
        if (root == nullptr) return nullptr; // 情况1: 没找到

        if (root->val > key) {
            // key 小，去左子树找
            root->left = deleteNode(root->left, key);
        } else if (root->val < key) {
            // key 大，去右子树找
            root->right = deleteNode(root->right, key);
        } else {
            // 找到了！执行删除逻辑：
            
            // 情况2 & 3: 只有左孩子，或只有右孩子，或者没孩子
            if (root->left == nullptr) {
                TreeNode* temp = root->right;
                delete root; // 释放内存
                return temp; // 返回右孩子（可能是nullptr）给父节点接住
            }
            if (root->right == nullptr) {
                TreeNode* temp = root->left;
                delete root;
                return temp;
            }

            // 情况4: 有两个孩子
            // 找到右子树的最小值（一直往左走）
            TreeNode* minNode = root->right;
            while (minNode->left != nullptr) {
                minNode = minNode->left;
            }
            // 1. 把接班人的值传上来
            root->val = minNode->val;
            // 2. 删掉右子树里那个重复的接班人节点
            root->right = deleteNode(root->right, minNode->val);
        }
        return root;
    }
};