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
    
    bool dfs(int now_node,
            int destination,
            const vector<vector<int>> &table,
            vector<int> &visit){
                bool out=0;
                if(now_node==destination){
                    return 1;            
                }
                else{
                    for(auto&it:table[now_node]){
                        int v=it;
                        if(visit[v]==0){
                            //如果没被访问过
                            visit[v]++;
                            out=dfs(v,destination,table,visit);
                            if(out==1)return 1;
                        }

                    }
                    return 0;
                }
            }
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        vector<int> visit(n);
        vector<vector<int>> table(n);
        
        //构造table
        for(const auto &it:edges){
            table[it[0]].push_back(it[1]);
            table[it[1]].push_back(it[0]);
        }
        return dfs(source,destination,table,visit);
    }
};


/*
给你一个有 n 个节点的 有向无环图（DAG），请你找出从节点 0 到节点 n-1 的所有路径并输出（不要求按特定顺序）

 graph[i] 是一个从节点 i 可以访问的所有节点的列表（即从节点 i 到节点 graph[i][j]存在一条有向边）。
*/

class Solution {
public:
    vector<int>visit;
    vector<int> one_out;
    vector<vector<int>> out;
    int out_num=0;
    void dfs(const vector<vector<int>> &table,
            int now_node,
            vector<int>&visit,
            vector<vector<int>>&out,
            int &out_num,
            vector<int>&one_out){
        if(now_node==table.size()-1){
            out.push_back(one_out);
            out_num++;
        }

        for(const auto &it:table[now_node]){
            if(visit[it]!=0){
                continue;
            }
            else{
                visit[it]++;
                one_out.push_back(it);
                dfs(table,it,visit,out,out_num,one_out);
                one_out.pop_back();
                visit[it]--;
            }
        }
    }
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        //先来做一下talbe
        one_out.push_back(0);
        visit.assign(graph.size(),0);
        // table.assign(graph.size(),vector<int>());
        // for(int i=0;i<graph.size();i++){
        //     table[i]=graph[i];

        // }
        dfs(graph,0,visit,out,out_num,one_out);
        return out;

    }
};

/*
给你一个正整数 n ，表示总共有 n 个城市，城市从 1 到 n 编号。
给你一个二维数组 roads ，其中 roads[i] = [ai, bi, distancei] 表示城市 ai 和 bi 之间有一条 双向 道路，
道路距离为 distancei 。城市构成的图不一定是连通的。
两个城市之间一条路径的 分数 定义为这条路径中道路的 最小 距离。
返回城市 1 和城市 n 之间的所有路径的 最小 分数
*/

class Solution {
public:
    vector<vector<pair<int,int>>> table;
    int minvalue=INT16_MAX;
    vector<int> pathvalue;
    vector<int> visited;
    void dfs(int now_node, const vector<vector<pair<int,int>>>& table) {
        // 1. 标记当前节点已访问
        visited[now_node] = true;
        
        // 2. 遍历邻居
        for(const auto& it : table[now_node]) {
            int next_node = it.first;
            int weight = it.second;

            // 只要这条边连着我们要找的连通块，它就是候选答案
            if (weight < min_val) min_val = weight;

            // 3. 只有没去过的点才继续递归，防止死循环
            if(!visited[next_node]) {
                dfs(next_node, table);
            }
        }
    }
    int minScore(int n, vector<vector<int>>& roads) {
        visited.assign(n+1,0);
        table.assign(n+1,vector<pair<int,int>>());
        for(auto&it:roads){
            int nownode=it[0];
            int next=it[1];
            int value=it[2];
            table[nownode].push_back({next,value});
            table[next].push_back({nownode,value});
        }
         dfs(1, table);
        return minvalue;
        
    }
};


/*
给定一个 row x col 的二维网格地图 grid ，其中：grid[i][j] = 1 表示陆地， grid[i][j] = 0 表示水域。

网格中的格子 水平和垂直 方向相连（对角线方向不相连）。整个网格被水完全包围，但其中恰好有一个岛屿
（或者说，一个或多个表示陆地的格子相连组成的岛屿）。

岛屿中没有“湖”（“湖” 指水域在岛屿内部且不和岛屿周围的水相连）。格子是边长为 1 的正方形。网格为长方形，且宽度和高度均不超过 100 。计算这个岛屿的周长。
*/

class Solution {
public:
    int sum=0;
void dfs(int r, int c, vector<vector<int>>& grid, int &sum) {
    // 统一检查：不管是哪个方向过来的，只要满足这两个条件，周长就加 1
    if (r < 0 || r >= grid.size() || c < 0 || c >= grid[0].size() || grid[r][c] == 0) {
        sum += 1;
        return;
    }

    // 如果是已经访问过的陆地，直接返回
    if (grid[r][c] == 2) {
        return;
    }

    // 标记已访问
    grid[r][c] = 2;

    // 无脑向四个方向递归即可
    dfs(r - 1, c, grid, sum); // 上
    dfs(r + 1, c, grid, sum); // 下
    dfs(r, c - 1, grid, sum); // 左
    dfs(r, c + 1, grid, sum); // 右
}
    int islandPerimeter(vector<vector<int>>& grid) {
        int r=-1;
        int c=-1;
        for(auto &block:grid){
            auto it=find(block.begin(), block.end(), 1); 
            if(it!=block.end()){
                r = &block - &grid[0]; 
                c=distance(block.begin(),it);
            }
        }
        if(r==-1)return 0;
        dfs(r,c,grid,sum);
        return sum;
    }
};

/*
给你一个整数 n 。现有一个包含 n 个顶点的 无向 图，顶点按从 0 到 n - 1 编号。
给你一个二维整数数组 edges 其中 edges[i] = [ai, bi] 表示顶点 ai 和 bi 之间存在一条 无向 边。
返回图中 完全连通分量 的数量。
如果在子图中任意两个顶点之间都存在路径，并且子图中没有任何一个顶点与子图外部的顶点共享边，
则称其为 连通分量 。
如果连通分量中每对节点之间都存在一条边，则称其为 完全连通分量 。
*/

class Solution {
public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
       vector<vector<int>> table(n);
        for(auto&it:edges){
            table[it[0]].push_back(it[1]);
            table[it[1]].push_back(it[0]);
        }
        
    }
};