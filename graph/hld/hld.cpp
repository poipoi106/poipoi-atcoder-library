#include<bits/stdc++.h>
using namespace std;
#define int long long

class hld{
    public:
    vector<vector<int>> graph;
    vector<int> parent;
    vector<vector<int>> child;
    vector<int> vertex;
    vector<int> id;
    vector<int> head;

    int dfs1(int v,int p){
        int s=1;
        int maxs=0;
        for(int i=0;i<child.at(v-1).size();i++){
            int minis=dfs1(child.at(v-1).at(i),v);
            s+=minis;
            if(maxs<minis){
                swap(child.at(v-1).at(0),child.at(v-1).at(i));
                maxs=minis;
            }
        }
        return s;
    }

    int cnt=1;
    void dfs2(int v,int p){
        id.at(v-1)=cnt;
        vertex.at(cnt-1)=v;
        cnt+=1;
        for(int i=0;i<child.at(v-1).size();i++){
            int nextv=child.at(v-1).at(i);
            if(i==0){
                head.at(nextv-1)=head.at(v-1);
            }
            else{
                head.at(nextv-1)=nextv;
            }
            dfs2(nextv,v);
        }
    }

    hld(vector<vector<int>> &graph){
        this->graph=graph;
        int n=graph.size();
        parent=vector<int>(n,-1);
        child=vector<vector<int>>(n,vector<int>(0,0));
        vertex=vector<int>(n,-1);
        id=vector<int>(n,-1);
        head=vector<int>(n,-1);

        deque<int> qu;
        int state;
        qu.push_back(1);
        vector<int> usedlist(n,0);
        usedlist.at(0)=1;
        while(qu.size()){
            state=qu.front();
            qu.pop_front();
            for(int i=0;i<graph.at(state-1).size();i++){
                int nextv=graph.at(state-1).at(i);
                if(usedlist.at(nextv-1)==0){
                    usedlist.at(nextv-1)=1;
                    qu.push_back(nextv);
                    child.at(state-1).push_back(nextv);
                    parent.at(nextv-1)=state;
                }
            }
        }

        dfs1(1,-1);

        head.at(0)=1;
        dfs2(1,-1);
    }
};

signed main(){
    int n;
    cin>>n;
    int u,v;
    vector<vector<int>> graph(n,vector<int>(0,0));
    for(int i=0;i<n-1;i++){
        cin>>u>>v;
        graph.at(u-1).push_back(v);
        graph.at(v-1).push_back(u);
    }
    hld hldtree(graph);
    /*
    for(int i=0;i<n;i++){
        cout<<"v="+to_string(i+1)+": ";
        if(hldtree.child.at(i).size()!=0){
            for(int j=0;j<hldtree.child.at(i).size()-1;j++){
                cout<<hldtree.child.at(i).at(j)<<" ";
            }
            cout<<hldtree.child.at(i).at(hldtree.child.at(i).size()-1)<<'\n';
        }
        else{
            cout<<'\n';
        }
    }
    */

    for(int i=0;i<n;i++){
        cout<<"v="+to_string(i+1)+": "<<hldtree.vertex.at(i)<<'\n';
    }



}