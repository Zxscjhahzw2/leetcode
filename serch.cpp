#include<cstdio>
#include<algorithm>
#include<vector>
#include<array>
#include<string>
#include <unordered_map>
#include<unordered_set>
#include <numeric>

using namespace std;

/*
给定一个未排序的整数数组 nums ，
找出数字连续的最长序列（不要求序列元素在原数组中连续）的长度。
请你设计并实现时间复杂度为 O(n) 的算法解决此问题。
*/

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        // 1. 将所有数字放入哈希表，实现 O(1) 查询
        unordered_set<int> num_set(nums.begin(), nums.end());
        int longestStreak = 0;

        for (int num : num_set) {
            // 2. 只有当 num 是一个序列的起点时，才开始计数
            // 如果 num-1 存在，说明 num 不是起点，跳过
            if (num_set.find(num - 1) == num_set.end()) {
                int currentNum = num;
                int currentStreak = 1;

                // 3. 不断查询下一个连续数字是否存在
                while (num_set.find(currentNum + 1) != num_set.end()) {
                    currentNum += 1;
                    currentStreak += 1;
                }

                // 4. 更新全局最大长度
                longestStreak = max(longestStreak, currentStreak);
            }
        }
        return longestStreak;
    }
};


/*
给定一个由不同正整数的组成的非空数组 nums ，考虑下面的图：
有 nums.length 个节点，按从 nums[0] 到 nums[nums.length - 1] 标记；
只有当 nums[i] 和 nums[j] 共用一个大于 1 的公因数时，nums[i] 和 nums[j]之间才有一条边。
返回 图中最大连通组件的大小 。

*/
class Solution {
public:
    struct DSU{
        vector<int> master_who;//记录每个人的master是谁
        vector<int> servent;//记录每个人从者个数
        int max;
        DSU(int n){
            master_who.resize(n);
            iota(master_who.begin(),master_who.end(),0);
            servent.assign(n,1);
            max=1;
        }
        int findboss(int n){
            if(master_who[n]==n)return n;
            return master_who[n]=findboss(master_who[n]);
        }
        void unite(int i,int j){//当两个数有公共因数的时候，要合并
            int boss_of_i=findboss(i);
            int boss_of_j=findboss(j);
            if(boss_of_i!=boss_of_j){
                if(servent[i]<servent[j]){
                    master_who[i]=j;
                    servent[j]+=servent[i];
                }
                else {
                        master_who[j]=i;
                        servent[i]+=servent[j];
                }   

            }
        }
    };

    int largestComponentSize(vector<int>& nums) {
        DSU D(nums.size());
        
        for(int i=0;i<nums.size();i++){

        }
    }
};


/*
给你一个整数 n ，表示网络上的用户数目。每个用户按从 0 到 n - 1 进行编号。

给你一个下标从 0 开始的二维整数数组 restrictions ，其中 restrictions[i] = [xi, yi] 意味着用户 xi 和用户 yi 不能 成为 朋友 ，
不管是 直接 还是通过其他用户 间接 。

最初，用户里没有人是其他用户的朋友。给你一个下标从 0 开始的二维整数数组 requests 表示好友请求的列表，
其中 requests[j] = [uj, vj] 是用户 uj 和用户 vj 之间的一条好友请求。

如果 uj 和 vj 可以成为 朋友 ，那么好友请求将会 成功 。
每个好友请求都会按列表中给出的顺序进行处理（即，requests[j] 会在 requests[j + 1] 前）。
一旦请求成功，那么对所有未来的好友请求而言， uj 和 vj 将会 成为直接朋友 。

返回一个 布尔数组 result ，其中元素遵循此规则：如果第 j 个好友请求 成功 ，那么 result[j] 就是 true ；否则，为 false 。

注意：如果 uj 和 vj 已经是直接朋友，那么他们之间的请求将仍然 成功
*/

class Solution {
public:
    struct DSU {
        vector<int> master_who;
        vector<int> friend_num;
        int max;
        DSU(int n){
            master_who.resize(n);
            iota(master_who.begin(),master_who.end(),0);
            friend_num.assign(n,1);
        }
        int find_master(int n){
            if(master_who[n]==n)return n;
            else return master_who[n]=find_master(master_who[n]);
        }
        void unite(int req1_master,int req2_master){
            if(friend_num[req1_master]>=friend_num[req2_master]){
                //2合并到1去
                master_who[req2_master]=req1_master;
                friend_num[req1_master]+=friend_num[req2_master];
            }
            else{
                master_who[req1_master]=req2_master;
                friend_num[req2_master]+=friend_num[req1_master];               
            }
        }
        bool is_forbiden(int m1, int m2, const vector<vector<int>>& restrictions){
            for(const vector<int>& res : restrictions){
                // 找到禁忌名单里这两个人的当前老大
                int r1 = find_master(res[0]);
                int r2 = find_master(res[1]);
                
                // 如果禁忌两人的老大 刚好是我们要合并的这两个老大
                if((r1 == m1 && r2 == m2) || (r1 == m2 && r2 == m1)){
                    return true; // 绝对不能合并
                }
            }
            return false;
        }

    };

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU d(n);
        int master1;
        int master2;
        bool if_;
        vector<bool> out;
        for(const vector<int>&req:requests){
            master1=d.find_master(req[0]);
            master2=d.find_master(req[1]);
            if(master1==master2){
                //直接返回true，啥操作都不用
                out.push_back(true);
            }
            else{
                if_=d.is_forbiden(master1,master2,restrictions);
                if_? out.push_back(false) : (d.unite(master1, master2), out.push_back(true));
            }
        }
        return out;
    }
};