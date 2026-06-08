#ifndef RIDEMANAGER_H_INCLUDED
#define RIDEMANAGER_H_INCLUDED
#include <iostream>
#include <string>
#include "Graph.h"
#include "Driver.h"
#include "DSU.h"
class RideManager
{
    const Graph &graph;
    DSU &dsu;
    const vector<Driver>&drivers;
    const vector<string>&idToLocation;
    public:
        RideManager(const Graph &g,DSU &ds,const vector<Driver> &drivers,const vector<string>&idToLocation);
        int findNearDriver(int ridersrc,int &outdistance)const;
        vector<int>computePath(int src,int dest) const;
};

#endif // RIDEMANAGER_H_INCLUDED
