#ifndef DSU_H_INCLUDED
#define DSU_H_INCLUDED
#include<iostream>
#include<vector>
#include<string>
using namespace std;
class DSU
{
    vector<int>parent;
    vector<int>rankel;
    public:
        DSU(int n);
        int findel(int x);
        void unite(int x,int y);
};
#endif // DSU_H_INCLUDED
