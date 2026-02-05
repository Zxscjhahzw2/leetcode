#include<cstdio>
#include<algorithm>
#include<vector>
#include<array>
#include<string>
#include <unordered_map>
#include<unordered_set>

using namespace std;



class Solution {
public:
    vector<int> findSmallestSetOfVertices(int n, vector<vector<int>>& edges) {
        unordered_set<int> unset;
        for(const vector<int>&num:edges){
            unset.insert(num[1]);
        }
        vector<int> out;
        for(int i=0;i<n;i++){
            if(unset.find(i)==unset.end())out.push_back(i);
        }
        return out;
    }
};


/*
给你一个有 n 个节点的 无向 图，节点编号为 1 到 n 。再给你整数 n 和一个二维整数数组 edges ，
其中 edges[i] = [ai, bi] 表示节点 ai 和 bi 之间有一条边。图不一定连通。
你可以给图中添加 至多 两条额外的边（也可以一条边都不添加），使得图中没有重边也没有自环。
如果添加额外的边后，可以使得图中所有点的度数都是偶数，返回 true ，否则返回 false 。
点的度数是连接一个点的边的数目。
*/

class Solution {
public:
    bool isPossible(int n, vector<vector<int>>& edges) {
        vector<int> degree(n + 1, 0);
        unordered_set<long long> unset;

        // 辅助函数：生成唯一的边 Key
        auto get_key = [](int u, int v) {
            if (u > v) swap(u, v);
            return (long long)u * 1000000LL + v;
        };

        for (const auto& edge : edges) {
            degree[edge[0]]++;
            degree[edge[1]]++;
            unset.insert(get_key(edge[0], edge[1]));
        }

        vector<int> odd_nodes;
        for (int i = 1; i <= n; i++) {
            if (degree[i] % 2 != 0) {
                odd_nodes.push_back(i);
            }
        }

        int k = odd_nodes.size();
        if (k == 0) return true;
        if (k > 4 || k % 2 != 0) return false;

        if (k == 2) {
            int a = odd_nodes[0], b = odd_nodes[1];
            // 方案 1：直接连 a, b
            if (unset.find(get_key(a, b)) == unset.end()) return true;
            
            // 方案 2：找一个中转点 i，连 (a, i) 和 (b, i)
            for (int i = 1; i <= n; i++) {
                if (i == a || i == b) continue;
                if (unset.find(get_key(a, i)) == unset.end() && 
                    unset.find(get_key(b, i)) == unset.end()) {
                    return true;
                }
            }
            return false;
        } 
        
        if (k == 4) {
            int a = odd_nodes[0], b = odd_nodes[1], c = odd_nodes[2], d = odd_nodes[3];
            // 情况 1: (a,b) 和 (c,d)
            if (unset.find(get_key(a, b)) == unset.end() && unset.find(get_key(c, d)) == unset.end()) return true;
            // 情况 2: (a,c) 和 (b,d)
            if (unset.find(get_key(a, c)) == unset.end() && unset.find(get_key(b, d)) == unset.end()) return true;
            // 情况 3: (a,d) 和 (b,c)
            if (unset.find(get_key(a, d)) == unset.end() && unset.find(get_key(b, c)) == unset.end()) return true;
            return false;
        }

        return false;
    }
};

/*
给你一张 无向 图，图中有 n 个节点，节点编号从 0 到 n - 1 （都包括）。同时给你一个下标从 0 开始的整数数组 values ，其中 values[i] 是第 i 个节点的 价值 。同时给你一个下标从 0 开始的二维整数数组 edges ，其中 edges[j] = [uj, vj, timej] 表示节点 uj 和 vj 之间有一条需要 timej 秒才能通过的无向边。最后，给你一个整数 maxTime 。

合法路径 指的是图中任意一条从节点 0 开始，最终回到节点 0 ，且花费的总时间 不超过 maxTime 秒的一条路径。你可以访问一个节点任意次。一条合法路径的 价值 定义为路径中 不同节点 的价值 之和 （每个节点的价值 至多 算入价值总和中一次）。

请你返回一条合法路径的 最大 价值。

注意：每个节点 至多 有 四条 边与之相连。
*/
class Solution {
public:
    int curmax=0;
    int visit[1005]={0};
    int maximalPathQuality(vector<int>& values, vector<vector<int>>& edges, int maxTime) {
        //先看edges，把我们的临接表构造出来
        int n=values.size();
        // vector<pair<int,int>> table[n];
        vector<vector<pair<int,int>>> table(n);
        pair<int,int> temp;
        for(const auto &it:edges){//无向图边权的存放
            temp.first=it[1];
            temp.second=it[2];
            table[it[0]].push_back(temp);
            temp.first=it[0];
            table[it[1]].push_back(temp);
        }
        //遍历所有可能的路径，更新最大值
        int curtime=0;
        int cursum=0;
        dfs(table,maxTime,0,curtime,cursum,values);
        return curmax;
    }
    void dfs(const vector<vector<pair<int,int>>> &table,
            int maxtime,
            int now_node,//当前节点
            int curtime,//已经用时
            int cursum,//总计和
            const vector<int>&values){

        if(now_node==0){
            curmax = max(curmax, cursum); 
        }
        for(const auto&it:table[now_node]){
            int v=it.first;
            int time=it.second;

            //先干嘛，计算下一个之间的curtime是否大于maxtime
            curtime+=time;
            if(curtime>maxtime){
                curtime-=time;
                continue;
            }
            else{
                bool firstVisit = false; // 【新增 3】记录本次是不是第一次访问 v
                if(visit[v] == 0){
                    cursum += values[v];
                    firstVisit = true;   // 标记：我刚才加过分了
                }
                visit[v]++;
                
                dfs(table, maxtime, v, curtime, cursum, values);
                
                // --- 【新增 4】手动回溯：必须和你上面的加法完全对称 ---
                visit[v]--;
                if(firstVisit){          // 只有刚才加过分的，现在才减掉
                    cursum -= values[v];
                }
                curtime -= time;         // 刚才加的时间，一定要减回来
            }
        }

    }
};
