// Job Sequencing Problem

// You are given two arrays: deadline[], and profit[], which represent a set of jobs, where each job is associated with a deadline, and a profit. Each job takes 1 unit of time to complete, and only one job can be scheduled at a time. You will earn the profit associated with a job only if it is completed by its deadline.

// Your task is to return the following two values

// Number of jobs selected for the maximum profit. 
// The total maximum profit by completing those jobs.
// Examples :

// Input: deadline[] = [4, 1, 1, 1], profit[] = [20, 10, 40, 30]
// Output: [2, 60]
// Explanation: Job1 and Job3 can be done with maximum profit of 60 (20 + 40).
// Input: deadline[] = [2, 1, 2, 1, 1], profit[] = [100, 19, 27, 25, 15]
// Output: [2, 127]
// Explanation: Job1 and Job3 can be done with maximum profit of 127 (100 + 27).
// Input: deadline[] = [3, 1, 2, 2], profit[] = [50, 10, 20, 30]
// Output: [3, 100]
// Explanation: Job1, Job3 and Job4 can be completed with a maximum profit of 100 (50 + 20 + 30).


// greedy method [o((n * maxDeadline) + nlongn)]

class Solution {
  public:
    vector<int> jobSequencing(vector<int> &deadline, vector<int> &profit) {
        priority_queue<pair<int, int>> pq;
        
        int n = profit.size();
        int total = 0, cnt = 0;
        int maxDeadline = -1;
        
        for(int i = 0; i< n; i++){
            pq.push({profit[i], deadline[i]});
            maxDeadline = max(maxDeadline, deadline[i]);
        }
        
        // creating the hashmap
        vector<int> hash(maxDeadline+1, -1);
        
        while(!pq.empty()){
            auto it = pq.top();
            pq.pop();
            int p = it.first;
            int d = it.second;
            
            // it will goes reverse till 1
            for(int i = d; i >= 1; i--){
                if(hash[i] == -1){
                    cnt++;
                    hash[i] = 1;
                    total += p;
                    break;
                }
            }
        }
        
        return {cnt, total};
    }
};



// Disjoint set(graph method): TC -> [o((n * alpha) + nlongn)]

class DisjointSet{
  public:
    vector<int> parent, size;
    
    DisjointSet(int n){
        parent.resize(n+1);
        size.resize(n+1, 1);
        
        for(int i = 0; i<= n; i++){
            parent[i] = i;
        }
    }
    
    int findPar(int node){
        if(parent[node] == node) return node;
        
        return parent[node] = findPar(parent[node]);
    }
    
    void unionBySize(int u, int v){
        int ulp_u = findPar(u);
        int ulp_v = findPar(v);
        
        // we cannot use the standard method here because we want to always
        // join the prevous element as parent for the current element
        // ex: current = 4 then we want to connect ndoes like 3 <- 4
        
        parent[ulp_u] = ulp_v;
    }
};

class Solution {
  public:
    vector<int> jobSequencing(vector<int> &deadline, vector<int> &profit) {
        priority_queue<pair<int, int>> pq;
        int total = 0, cnt = 0;
        int maxDeadline = -1;
        int n = profit.size();
        
        for(int i = 0; i< n; i++){
            pq.push({profit[i], deadline[i]});
            maxDeadline = max(maxDeadline, deadline[i]);
        }
        
        DisjointSet ds(maxDeadline);
        vector<int> visit(maxDeadline + 1, -1);
        
        while(!pq.empty()){
            auto it = pq.top();
            pq.pop();
            int p = it.first;
            int d = it.second;
            
            // check disjoint set if deadline node is available or its parent availabel or not
            // since the deadline minimum value is 1 not 0. so it is 1 based array hypothicically
            
            int node = ds.findPar(d);
            
            if(node > 0){
                if(visit[node] == -1){
                    visit[node] = 1;
                    cnt++;
                    total += p;
                    
                    ds.unionBySize(node, node-1);
                }
            }
        }
        return {cnt, total};
    }
};