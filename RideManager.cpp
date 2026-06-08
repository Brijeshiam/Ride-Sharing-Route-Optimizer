#include "RideManager.h"
#include <iostream>
#include<algorithm>
using namespace std;
#include <climits>
#include <vector>
#include <string>
#include <limits>
RideManager::RideManager(const Graph &g, DSU &ds, const vector<Driver> &driv, const vector<string> &idToLoc)
    : graph(g), dsu(ds), drivers(driv), idToLocation(idToLoc){}
int RideManager::findNearDriver(int ridesrc,int &outdistance)const
{
    vector<int> dist,parent;
    graph.dijkstra(ridesrc,dist,parent);
    const int INF = numeric_limits<int>::max();
    int bestindex = -1;
    int besdist = INF;
    for(int i =0;i<(int)drivers.size();i++)
    {
        int dloc = drivers[i].getLocation();
        if(dsu.findel(dloc) != dsu.findel(ridesrc))continue;
        if(dist[dloc] < besdist)
        {
            besdist = dist[dloc];
            bestindex = i;
        }

    }
    if(bestindex == -1)
    {
        outdistance = -1;
        return -1;
    }
    else
    {
        outdistance = besdist;
        return bestindex;
    }
}
vector<int>RideManager::computePath(int src,int dest)const
{
    vector<int>dist,parent;
    graph.dijkstra(src,dist,parent);
    vector<int>path;
    if(dest<0 || dest >=(int)parent.size())return path;
    if(dist[dest] == numeric_limits<int>::max()) return path;
    int cur = dest;
    while(cur !=-1)
    {
        path.push_back(cur);
        cur = parent[cur];
    }
    reverse(path.begin(),path.end());
    return path;
}
