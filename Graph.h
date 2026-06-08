#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED
#include <iostream>
#include<climits>
#include<utility>
#include<queue>
#include<climits>
#include <list>
using namespace std;
class Graph
{
        int V;
        list<pair<int,int>>*adj;
    public:
        Graph(int V);
        void addedge(int u,int v,int w);
        void printGraph(const vector<string>& idToLocation)const;
        void dijkstra(int src,vector<int> &dist,vector<int>&parent)const;

};

#endif // GRAPH_H_INCLUDED
