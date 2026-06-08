#include "Driver.h"
#include <iostream>
#include<string>
Driver::Driver(int i,string nam,int lo)
{
    this->id = i;
    this->name = nam;
    this->location = lo;

}
int Driver::getId()const{return id;}
string Driver::getName()const{return name;}
int Driver::getLocation()const{return location;}
void Driver::printInfo(const vector<string>& idToLocation)const
{
    cout<<"Driver id:"<<id<<"Name:"<<name<<endl;
    cout<<"Location:"<<idToLocation[location] <<endl;
}
