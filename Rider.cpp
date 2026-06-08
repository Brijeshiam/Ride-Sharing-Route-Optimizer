#include "Rider.h"
#include<iostream>
#include<vector>
#include<string>
using namespace std;
Rider::Rider(int source,int destination)
{
    this->source = source;
    this->destination = destination;
}
int Rider::getdes()const{return destination;}
int Rider::getsource()const{return source;}
void Rider::printInfo(const vector<string>& idToLocation)const
{
    cout<<"Sourcer:"<<idToLocation[source]<<" Destination:"<<idToLocation[destination];
}
