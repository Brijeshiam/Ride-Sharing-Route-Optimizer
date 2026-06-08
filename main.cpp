#include <iostream>
#include<vector>
#include<map>
#include<string>
#include "Driver.h"
#include "Rider.h"
#include"Graph.h"
#include "DSU.h"
#include <set>
#include "RideManager.h"
#include<limits>
using namespace std;
int main()
{
        int V;
        cout<<"  ENTER THE NUMBER OF LOCATIONS :";
        cin>>V;
        vector<string> idToLocation(V);
        map<string,int> locationToId;
        for(int i =0;i<V;i++)
        {
            string name;
            cout<<"ENTER THE LOCATION NAME "<<i+1<<":";
            cin>>ws;
            getline(cin,name);
            if(name.empty()){getline(cin,name);}
            idToLocation[i] = name;
            locationToId[name] = i;
        }
        int E;
        cout<<"ENTER THE NUMBER OF ROADS :";
        cin>>E;
        Graph g(V);
        vector<tuple<int,int,int>> edges;
        cout<<"ENTER THE EDGES (FROM TO WITH DISTANCE) WITH LOCATION NAMES(each on new line) :"<<endl;
        for(int i =0;i<E;i++)
        {
            string uname,vname;
            int we;
            cin>>uname>>vname>>we;
            if((locationToId.find(uname) == locationToId.end()) ||(locationToId.find(vname) == locationToId.end()))
            {
                cout<<"INVALID LOCATION NAMES:"<<uname<<" " <<vname<<"\n";
                --i;
                continue;
            }
            int u =locationToId[uname];
            int v = locationToId[vname];
            g.addedge(u,v,we);
            edges.push_back({u,v,we});

        }
        cout<<"CITY MAP :\n";
        g.printGraph(idToLocation);
        char choice;
        cout<<"\n DO YOU WANT TO BLOCK SOME ROADS FOR SAFETY PURPOSE:?IS(y/n):";
        cin>>choice;
        set<pair<int,int>>blockedpairs;
        if(choice == 'Y' || choice == 'y')
        {
            int b;
            cout<<"ENTER THE NUMBER OF BLOCKED  ROADS :";
            cin>>b;
            cout<<"ENTER THE NAMES (FORM TO)   IN (each new line)\n";
            for(int i =0;i<b;i++)
            {
                string aname,bname;
                cin>>ws;
                getline(cin,aname);
                getline(cin,bname);
                if((locationToId.find(aname) == locationToId.end()) || locationToId.find(bname) == locationToId.end())
                {
                    cout<<"invalid location names:"<<aname<<" " <<bname<<endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    --i;
                    continue;
                }
                int a =   locationToId[aname], bb = locationToId[bname];
                blockedpairs.insert({min(a,bb),max(a,bb)});
            }
        }
        DSU dsu(V);
        for(auto &t:edges)
        {
            int u,v,w;
            tie(u,v,w) = t;
            auto key = make_pair(min(u,v),max(u,v));
            if(blockedpairs.find(key) == blockedpairs.end())
            {
                dsu.unite(u,v);
            }
        }
        int numdriver;
        cout<<"ENTER THE NUMBER OF DRIVERS :";
        cin>>numdriver;
        vector<Driver>drivers;
        for(int i =0;i<numdriver;i++)
        {
            string name,loc;
            cout<<"Driver "<<i +1 <<" name:";
            cin>>ws;
            getline(cin,name);
            cout<<"Driver "<<i+1<<" location:";
            getline(cin,loc);
            if(locationToId.find(loc) == locationToId.end())
            {
                cout<<"In valid location \n Try again";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                --i;
                continue;
            }
            int locnum= locationToId[loc];
            drivers.push_back(Driver(i+1,name,locnum));
        }
        cout<<"\n Drivers info :"<<endl;
        for(auto &d:drivers)
        {
            d.printInfo(idToLocation);
        }
        string srcname,destname;
        cout<<"\n ENTER THE SOURCE NAME:";
        cin>>ws;
        getline(cin,srcname);
        cout<<"\nENTER THE  DESTINATION:";
        getline(cin,destname);
        if(locationToId.find(srcname) == locationToId.end()  || locationToId.find(destname) == locationToId.end())
        {
            cout<<"\n INVALID LOCATIONS.EXITING.\n";
            return 0;
        }

        Rider rider(locationToId[srcname],locationToId[destname]);
        cout<<"RIDER(INFO)"<<endl;
        rider.printInfo(idToLocation);
        RideManager rm(g,dsu,drivers,idToLocation);
        int driverdistance;
        int bestindx = rm.findNearDriver(rider.getsource(),driverdistance);
        if(bestindx == -1)
        {
            cout<<"NO REACHABLE DRIVERS AVAILABLE FOR THIS RIDER \n";
            return 0;
        }
        //path from the rider to driver
        const Driver& assigned = drivers[bestindx];
        cout << "\nAssigned Nearest Driver: ID = "<<assigned.getId()<<" Name ="<<assigned.getName()<<" at location "<<idToLocation[assigned.getLocation()]<<endl;
        cout<<"DISTANCE FROM RIDER TO DRIVER :"<<driverdistance<<endl;
        cout<<"Path Rider ->Driver:";
        vector<int>pathtodriver = rm.computePath(drivers[bestindx].getLocation(),rider.getsource());
        for(size_t i =0;i<pathtodriver.size();i++)
        {
            cout<<idToLocation[pathtodriver[i]];
            if(i+1 <pathtodriver.size())cout<<"->";

        }
        cout<<endl;
        //rider to  destination
        vector<int>tripPath = rm.computePath(rider.getsource(),rider.getdes());
        if(tripPath.empty())
        {
            cout<<"destination unable to reach from the  source:\n";
        }
        else
        {
                vector<int>dist,parent;
                g.dijkstra(rider.getsource(),dist,parent);
                int tripDistance = dist[rider.getdes()];
                cout<<"Trip distance :"<<tripDistance<<endl;
                cout<<"Trip path:";
                for(size_t i =0;i<tripPath.size();i++ )
                {
                    cout<<idToLocation[tripPath[i]];
                    if(i+1 < tripPath.size())cout<<"->";
                }
                cout<<endl;
        }

        return 0;

}
