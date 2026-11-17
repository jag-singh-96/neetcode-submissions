class Solution {
public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {

        unordered_map<int,vector<int>> map;

        for(auto p: prerequisites){
            map[p[0]].push_back(p[1]);
        };

        vector<int> in(numCourses,0);

        for(int i = 0; i < numCourses; i++){
            for(auto j: map[i]){
                in[j]++;
            }
        }

        queue<int> q;

        for(int i = 0; i < numCourses; i++){
            if(in[i] == 0){
                q.push({i});
            }
        }

        vector<unordered_set<int>> v(numCourses);
        while(!q.empty()){


            int node = q.front();
            q.pop();

            for(auto n: map[node]){
                v[n].insert(node);
                for(auto x: v[node]){
                    v[n].insert(x);       
                }
                in[n]--;
                if(in[n] == 0){
                    q.push(n);
                }
            }
        }

        vector<bool> ans(queries.size(),false);

        if(numCourses != v.size()) return ans;


        int index = 0;

        for(auto q : queries){

            ans[index++] = (v[q[1]].count(q[0])>0);

        }

        return ans;








    }
};