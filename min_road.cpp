#include<cstdio>
#include<algorithm>
#include<vector>
#include<array>
#include<string>
#include <unordered_map>
#include<unordered_set>
#include<queue>

using namespace std;


/*
有 n 个网络节点，标记为 1 到 n。
给你一个列表 times，表示信号经过 有向 边的传递时间。 
times[i] = (ui, vi, wi)，其中 ui 是源节点，vi 是目标节点，
 wi 是一个信号从源节点传递到目标节点的时间。
现在，从某个节点 K 发出一个信号。需要多久才能使所有节点都收到信号？
如果不能使所有节点收到信号，返回 -1 。
*/

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>  q;
        //小根堆，先出小的，距离放第一个
        vector<int> parent(n+1,-1);
        vector<int> find_distance(n+1,2147483647);
        find_distance[k] = 0;
        vector<vector<pair<int,int>>> adj(n+1);
        q.push({0,k});
        pair<int,int> now_node;
        int now_distance;
        int nownownode;
        for(auto& time:times){
            adj[time[0]].push_back({time[2],time[1]});
        }
        while(!q.empty()){
            now_distance=now_node.first=q.top().first;
            nownownode=now_node.second=q.top().second;
            q.pop();
            if(now_distance>find_distance[nownownode])continue;

            for(auto &onenode:adj[nownownode]){
                int nextnode=onenode.second;
                int nextdis=onenode.first;
                if(nextdis+find_distance[nownownode]<find_distance[nextnode]){
                    find_distance[nextnode]=nextdis+find_distance[nownownode];
                    q.push({find_distance[nextnode],nextnode});
                }
            }

        }
        if(*max_element(find_distance.begin()+1,find_distance.end())==2147483647)return -1;
       return  *max_element(find_distance.begin()+1,find_distance.end());
    }
};

/*
给你一个整数 n ，它表示一个 带权有向 图的节点数，节点编号为 0 到 n - 1 。

同时给你一个二维整数数组 edges ，其中 edges[i] = [fromi, toi, weighti] ，表示从 fromi 到 toi 有一条边权为 weighti 的 有向 边。

最后，给你三个 互不相同 的整数 src1 ，src2 和 dest ，表示图中三个不同的点。

请你从图中选出一个 边权和最小 的子图，使得从 src1 和 src2 出发，在这个子图中，都 可以 到达 dest 。如果这样的子图不存在，请返回 -1 。

子图 中的点和边都应该属于原图的一部分。子图的边权和定义为它所包含的所有边的权值之和。
*/

class Solution {
public:
// 传入 n, 起点, 和邻接表
    typedef pair<long long, int> PII;
    // 修正后的 Dijkstra：匹配你 table[u].push_back({weight, node}) 的存法
    vector<long long> dijkstra(int n, int startNode, const vector<vector<pair<int, int>>>& adj) {
        vector<long long> dist(n, INF); 
        dist[startNode] = 0;

        // 小顶堆：{当前距离, 当前节点}
        priority_queue<PII, vector<PII>, greater<PII>> q;
        q.push({0, startNode});

        while (!q.empty()) {
            long long d = q.top().first;
            int u = q.top().second;
            q.pop();

            if (d > dist[u]) continue;

            for (auto& edge : adj[u]) {
                // 注意这里！！根据你的存法：first 是权重，second 是目标点
                int weight = edge.first; 
                int v = edge.second;     
                
                if (dist[v] > dist[u] + weight) {
                    dist[v] = dist[u] + weight;
                    q.push({dist[v], v});
                }
            }
        }
        return dist;
    }
    long long minimumWeight(int n, vector<vector<int>>& edges, int src1, int src2, int dest) {
        vector<vector<pair<int,int>>> table(n);//第一个为距离，第二个为点
        vector<vector<pair<int,int>>> reserve_table(n);
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;
        int nextnode;
        int nextdis;
        int nownode;
        int nowdis;
        for(auto &edge:edges){
            table[edge[0]].push_back({edge[2],edge[1]});
            reserve_table[edge[1]].push_back({edge[2],edge[0]});
        }
        vector<long long> distance_of_src1(n,INF);
        vector<long long> distance_of_src2(n,INF);
        vector<long long> distance_of_dest(n,INF);
        //第一轮dijistra，src1
        // q.push({0,src1});
        // while (!q.empty())
        // {
        //     nowdis=q.top().first;
        //     nownode=q.top().second;
        //     q.pop();
        //     if(nowdis>distance_of_src1[nownode])continue;

        //     for(auto &tableble:table[nownode]){
        //         nextnode=tableble.second;
        //         nextdis=tableble.first;
        //         if(distance_of_src1[nextnode]>distance_of_src1[nownode]+nextdis){
        //             //更新
        //             distance_of_src1[nextnode]=distance_of_src1[nownode]+nextdis;
        //             q.push({distance_of_src1[nextnode],nextnode});
        //         }
        //     }
        // }
        distance_of_src1=dijkstra(n,src1,table);
        //二轮
        distance_of_src2=dijkstra(n,src2,table);
        //三轮
        distance_of_dest=dijkstra(n,dest,reserve_table);
        long long mindis=INF;
        for(int i=0;i<n;i++){
            mindis=min(distance_of_src1[i]+distance_of_src2[i]+distance_of_dest[i],mindis);
        }
        if (mindis==INF)return -1;
        return mindis;
    }
};

/*
给你一个有 n 个节点的 有向带权 图，节点编号为 0 到 n - 1 。
图中的初始边用数组 edges 表示，
其中 edges[i] = [fromi, toi, edgeCosti] 表示从 fromi 到 toi 有一条代价为 edgeCosti 的边。
请你实现一个 Graph 类：
Graph(int n, int[][] edges) 初始化图有 n 个节点，并输入初始边。
addEdge(int[] edge) 向边集中添加一条边，其中 edge = [from, to, edgeCost] 。
数据保证添加这条边之前对应的两个节点之间没有有向边。
int shortestPath(int node1, int node2) 返回从节点 node1 到 node2 的路径 最小 代价。
如果路径不存在，返回 -1 。一条路径的代价是路径中所有边代价之和。
*/

class Graph {
public:
    #define INF 1e9
    vector<vector<pair<int, int>>> adj; //第一个为距离，第二个参数是下一个点
    vector<vector<int>> dis;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;
    vector<int> state;//用来表示有没有找过
    int nownode;
    int nowdis;
    int nextnode;
    int nextdis;
    Graph(int n, vector<vector<int>>& edges) {
        adj.assign(n,vector<pair<int,int>>());
        dis.assign(n,vector<int>(n,INF));
        state.assign(n,0);
        for(auto&edge:edges){
            adj[edge[0]].push_back({edge[2],edge[1]});
        }

    }
    
    void addEdge(vector<int> edge) {
      fill(state.begin(), state.end(), 0); // 这一行代替循环      
        adj[edge[0]].push_back({edge[2],edge[1]});
    }
    
    int shortestPath(int node1, int node2) {
        if(state[node1]==1){
            if(dis[node1][node2]==INF)return -1;
            return dis[node1][node2];          
        }
        fill(dis[node1].begin(), dis[node1].end(), INF);
        dis[node1][node1] = 0;
        //node1开始找node2，先查表看有没有找过吗？
        q.push({0,node1});
        while (!q.empty())
        {
            nownode=q.top().second;
            nowdis=q.top().first;
            q.pop();
            if(dis[node1][nownode]<nowdis)continue;

            for(auto&node :adj[nownode]){
                nextnode=node.second;
                nextdis=node.first;
                if(dis[node1][nextnode]>nextdis+dis[node1][nownode]){
                    dis[node1][nextnode]=nextdis+dis[node1][nownode];
                    q.push({dis[node1][nextnode],nextnode});
                }
            }
        }
        state[node1]=1;
        if(dis[node1][node2]==INF)return -1;
        return dis[node1][node2];
        
    }
};

