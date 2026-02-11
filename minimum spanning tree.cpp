#include<cstdio>
#include<algorithm>
#include<vector>
#include<array>
#include<string>
#include <unordered_map>
#include<unordered_set>
#include <numeric> // 必须包含这个头文件
using namespace std;


/*
给你一个points 数组，表示 2D 平面上的一些点，其中 points[i] = [xi, yi] 。
连接点 [xi, yi] 和点 [xj, yj] 的费用为它们之间的 
曼哈顿距离 ：|xi - xj| + |yi - yj| ，其中 |val| 表示 val 的绝对值。
请你返回将所有点连接的最小总费用。只有任意两点之间 有且仅有 一条简单路径时，
才认为所有点都已连接。
*/

class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int num=points.size();
        const int INF=1e9;
        vector<int>visited(num,0);//0表示没有访问过
        vector<int>mindist(num,INF);
        visited[0]=1;
        mindist[0]=0;
        int sum=0;
        int pre=0;
        for(int i=0;i<num;i++){//用于记数的
            //更新mindist
            for(int j=0;j<num;j++){
                if(visited[j]) continue;
                mindist[j]=min(abs(points[j][0]-points[pre][0])+abs(points[j][1]-points[pre][1]),mindist[j]);

            }
            auto it=min_element(mindist.begin(),mindist.end());
            sum+=*it;
            pre=it-mindist.begin();
            mindist[pre]=INF;
            visited[pre]=1;
        }
        return sum;

    }
};

/*
给你一个 n 个点的带权无向连通图，节点编号为 0 到 n-1 ，
同时还有一个数组 edges ，
其中 edges[i] = [fromi, toi, weighti] 表示在 fromi 和 toi 节点之间有一条带权无向边。
最小生成树 (MST) 是给定图中边的一个子集，它连接了所有节点且没有环，而且这些边的权值和最小。
请你找到给定图中最小生成树的所有关键边和伪关键边。如果从图中删去某条边，
会导致最小生成树的权值和增加，那么我们就说它是一条关键边。
伪关键边则是可能会出现在某些最小生成树中但不会出现在所有最小生成树中的边。
请注意，你可以分别以任意顺序返回关键边的下标和伪关键边的下标。
*/
class Solution {
public:
    struct unionfind {
        vector<int> parent;
        unionfind(int n) {
            parent.assign(n, 0);
            iota(parent.begin(), parent.end(), 0);
        }
        int find(int i) {
            if (parent[i] == i) return i;
            return parent[i] = find(parent[i]);
        }
        bool unite(int i, int j) {
            int i_parent = find(i);
            int j_parent = find(j);
            if (i_parent != j_parent) {
                parent[i_parent] = j_parent;
                return true;
            }
            return false;
        }
    };

    int getMST(int n, const vector<vector<int>>& edges, int skip_idx = -1, int force_idx = -1) {
        int sum = 0;
        int edges_count = 0;
        unionfind u(n);

        // 1. 处理强制边
        if (force_idx != -1) {
            if (u.unite(edges[force_idx][0], edges[force_idx][1])) {
                sum += edges[force_idx][2];
                edges_count++;
            }
        }

        // 2. 遍历所有边
        for (int i = 0; i < edges.size(); i++) {
            // 关键修正：这里统一使用排序后的下标 i 比对
            if (i == skip_idx || i == force_idx) continue;

            if (u.unite(edges[i][0], edges[i][1])) {
                sum += edges[i][2];
                edges_count++;
            }
        }

        // 判断是否成树 (n个点必须有n-1条边)
        return (edges_count == n - 1) ? sum : 1e9;
    }

    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        int m = edges.size();
        // 关键修正：初始化为 2 个子 vector
        vector<vector<int>> out(2); 

        for (int i = 0; i < m; i++) {
            edges[i].push_back(i); // [u, v, w, 原始ID]
        }

        // 排序
        sort(edges.begin(), edges.end(), [](auto& a, auto& b) {
            return a[2] < b[2];
        });

        int min_sum = getMST(n, edges, -1, -1);

        for (int i = 0; i < m; i++) {
            // --- 1. 关键边判定 ---
            // 删掉这条边，总成本变大（或者连不通）
            if (getMST(n, edges, i, -1) > min_sum) {
                out[0].push_back(edges[i][3]); // 存原始ID
            } 
            // --- 2. 伪关键边判定 ---
            // 如果它不是关键边，但强行包含它后总成本依然等于最小成本
            else if (getMST(n, edges, -1, i) == min_sum) {
                out[1].push_back(edges[i][3]); // 存原始ID
            }
        }
        return out;
    }
};