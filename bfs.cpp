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
给你一个大小为 m x n 的整数矩阵 isWater ，
它代表了一个由 陆地 和 水域 单元格组成的地图。
如果 isWater[i][j] == 0 ，格子 (i, j) 是一个 陆地 格子。
如果 isWater[i][j] == 1 ，格子 (i, j) 是一个 水域 格子。
你需要按照如下规则给每个单元格安排高度：
每个格子的高度都必须是非负的。
如果一个格子是 水域 ，那么它的高度必须为 0 。
任意相邻的格子高度差 至多 为 1 。
当两个格子在正东、南、西、北方向上相互紧挨着，
就称它们为相邻的格子。（也就是说它们有一条公共边）
找到一种安排高度的方案，使得矩阵中的最高高度值 最大 。
请你返回一个大小为 m x n 的整数矩阵 height ，
其中 height[i][j] 是格子 (i, j) 的高度。
如果有多种解法，请返回 任意一个 
*/

class Solution {
public:
    vector<vector<int>> highestPeak(vector<vector<int>>& isWater) {
        int m = isWater.size();
        int n = isWater[0].size();
        
        // 1. 初始化结果矩阵：-1 表示陆地（未访问），0 表示水域
        vector<vector<int>> res(m, vector<int>(n, -1));
        queue<pair<int, int>> q;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (isWater[i][j] == 1) {
                    res[i][j] = 0; // 水域高度为 0
                    q.push({i, j});
                }
            }
        }

        // 方向数组：上下左右
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        // 2. 多源 BFS
        while (!q.empty()) {
            pair<int, int> curr = q.front();
            q.pop();
            int x = curr.first;
            int y = curr.second;

            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];

                // 越界检查 且 必须是未访问过的陆地 (-1)
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && res[nx][ny] == -1) {
                    res[nx][ny] = res[x][y] + 1; // 关键：高度加 1
                    q.push({nx, ny});
                }
            }
        }

        return res; // 返回整个矩阵
    }
};

/*
有 n 个人，每个人都有一个  0 到 n-1 的唯一 id 。
给你数组 watchedVideos  和 friends ，
其中 watchedVideos[i]  和 friends[i] 分别表示 id = i 的人观看过的视频列表和他的好友列表。
Level 1 的视频包含所有你好友观看过的视频，level 2 的视频包含所有你好友的好友观看过的视频，
以此类推。一般的，Level 为 k 的视频包含所有从你出发，最短距离为 k 的好友观看过的视频。
给定你的 id  和一个 level 值，请你找出所有指定 level 的视频，
并将它们按观看频率升序返回。如果有频率相同的视频，请将它们按字母顺序从小到大排列。
*/

class Solution {
public:
    vector<string> watchedVideosByFriends(vector<vector<string>>& watchedVideos, 
                                        vector<vector<int>>& friends, 
                                        int id, int level) {
        int n = friends.size();
        vector<bool> visited(n, false);
        queue<int> q;

        // 1. BFS 寻找第 level 层的所有好友
        q.push(id);
        visited[id] = true;
        int currentLevel = 0;

        while (!q.empty() && currentLevel < level) {
            int size = q.size(); // 当前层的节点数量
            for (int i = 0; i < size; ++i) {
                int u = q.front();
                q.pop();
                for (int v : friends[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q.push(v);
                    }
                }
            }
            currentLevel++; // 处理完一层，层数+1
        }

        // 此时队列 q 中剩下的全部都是第 level 层的好友 ID
        // 2. 统计这些好友看过的视频频率
        unordered_map<string, int> counts;
        while (!q.empty()) {
            int friendId = q.front();
            q.pop();
            for (const string& video : watchedVideos[friendId]) {
                counts[video]++;
            }
        }

        // 3. 将 map 转换为 vector 以便排序
        vector<pair<int, string>> freqList;
        for (auto& it : counts) {
            // 这里存为 {频率, 视频名} 方便排序
            freqList.push_back({it.second, it.first});
        }

        // 4. 按照题目要求排序：
        // 优先级 1: 频率升序
 sort(freqList.begin(), freqList.end(), [](const pair<int, string>& a, const pair<int, string>& b) {        // 优先级 2: 字母顺序升序（字典序）
       
            if (a.first != b.first) {
                return a.first < b.first; // 频率不同，频率小的在前
            }
            return a.second < b.second; // 频率相同，字母小的在前
        });

        // 5. 提取结果
        vector<string> out;
        for (auto& p : freqList) {
            out.push_back(p.second);
        }

        return out;
    }
};



/*
给定一个整数 n，即有向图中的节点数，其中节点标记为 0 到 n - 1。
图中的每条边为红色或者蓝色，并且可能存在自环或平行边。
给定两个数组 redEdges 和 blueEdges，其中：
redEdges[i] = [ai, bi] 表示图中存在一条从节点 ai 到节点 bi 的红色有向边，
blueEdges[j] = [uj, vj] 表示图中存在一条从节点 uj 到节点 vj 的蓝色有向边。
返回长度为 n 的数组 answer，
其中 answer[X] 是从节点 0 到节点 X 的红色边和蓝色边交替出现的最短路径的长度。
如果不存在这样的路径，那么 answer[x] = -1。
*/


class Solution {
public:
    vector<int> shortestAlternatingPaths(int n, 
                vector<vector<int>>& redEdges,
                vector<vector<int>>& blueEdges) {
        vector<vector<int>> dist(n);
        vector<vector<int>> dist(n);
        dist[0][0]=0;//到达0点，最后一步是红色    dist[节点][到达该节点的颜色]
        dist[0][1]=0;//到达0点，最后一步是蓝色
        


    }
};