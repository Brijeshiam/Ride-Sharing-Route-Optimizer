#ifndef RIDER_H_INCLUDED
#define RIDER_H_INCLUDED
#include<iostream>
#include<vector>
#include<string>
using namespace std;
class Rider
{
    int source;
    int destination;
    public:
        Rider(int source,int destination);
        int getsource()const;
        int getdes()const;
        void printInfo(const vector<string> &idToLocation)const;

};

#endif // RIDER_H_INCLUDED
