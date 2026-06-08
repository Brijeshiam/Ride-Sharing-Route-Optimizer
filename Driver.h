#ifndef DRIVER_H_INCLUDED
#define DRIVER_H_INCLUDED
#include <iostream>
#include <string>
#include<vector>
using namespace std;
class Driver
{
    int id;
    string name;
    int location;
    public:
        Driver(int id,string name,int location);
        int getId()const;
        string getName()const;
        int getLocation()const;
        void printInfo(const vector<string>&idToLocation)const;
};

#endif // DRIVER_H_INCLUDED
