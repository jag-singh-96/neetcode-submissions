class Solution {
public:

    vector<int> dfs(unordered_map<int, vector<int>> adj,vector<bool> present){

        vector<int> in(26,0);

        for(auto m: adj){
            for(auto i: m.second){
                in[i]++;
            }
        }

        queue<int> q;

        for(int i = 0; i < 26; i++){
            if(present[i] == true){
                if(in[i] == 0){
                    q.push(i);
                }
            }
            
        }

        vector<int> v;

        while(!q.empty()){
            int node = q.front();
            q.pop();
            v.push_back(node);
            for(auto x: adj[node]){
                in[x]--;
                if(in[x]==0){
                    q.push(x);
                }
            }
        }

        for(int i = 0; i < 26; i++){
            if(present[i] && in[i] > 0) return {};
        }

        return v;


    }

    string foreignDictionary(vector<string>& words) {

        int n = words.size();

        vector<bool> present(26, false);
        for(auto& w : words){
            for(char c : w){
                present[c-'a'] = true;
            }
        }

        unordered_map<int, vector<int>> adj;


        for(int i = 1; i < n; i++){
            string s1 = words[i-1];
            string s2 = words[i];

            int len = min(s1.length(),s2.length());
            
            bool found = false;
            for(int j = 0; j < len; j++){
                if(s1[j] != s2[j]){
                    found = true;
                    adj[s1[j]-'a'].push_back(s2[j]-'a');
                    break;
                }
            }

            if(!found && s1.length() > s2.length()) return "";
        }

        vector<int> top = dfs(adj,present);

        string str = "";
        for(int i = 0; i < top.size(); i++){
            str += top[i] + 'a';
        }
        return str;
    }
};
