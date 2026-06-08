#include "Graph.h"
#include<iostream>
#include<vector>
#include<string>
#include<queue>
#include<limits>
Graph::Graph(int v)
{
    this->V = v;
    adj = new list<pair<int,int>>[v];
}
void Graph::addedge(int u,int v,int w)
{
    if(u < 0 || u >=V || v<0 || v>=V)return;
    adj[u].push_back({v,w});
    adj[v].push_back({u,w});
}
void Graph::printGraph(const vector<string>& idToLocation)const
{
    cout<<"Graph representation adjacency list"<<endl;

    for (int i = 0;i<V;i++)
    {
        cout<<"Location:From "<<idToLocation[i]<<" to";
        for(auto edge:adj[i])
        {
            cout<<"  "<<idToLocation[edge.first]<<" the distance is:"<<edge.second<<endl;
        }
    }
}
void Graph::dijkstra(int src,vector<int>&dist,vector<int>&parent)const
{
    const int INF = numeric_limits<int>::max();
    dist.assign(V,INF);
    parent.assign(V,-1);
    priority_queue< pair<int,int> , vector<pair<int,int>>,greater<pair<int,int>>>pq;
    dist[src] = 0;
    pq.push({0,src});
    while(! pq.empty())
    {
        pair<int,int>top = pq.top();
        int d = top.first;
        int u = top.second;
        pq.pop();
        if (d > dist[u])continue;
        for(auto &edge:adj[u])
        {
            int v = edge.first;
            int w = edge.second;
            if ( dist[u] +w <dist[v] )
            {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v],v});
            }

        }
    }
}
