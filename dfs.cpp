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
