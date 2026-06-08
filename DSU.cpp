#include "DSU.h"
#include<iostream>
using namespace std;
#include<vector>;
#include<string>
DSU::DSU(int n)
{
    rankel.resize(n,0);
    parent.resize(n);
    for(int i =0 ;i <n;i++)
    {
        parent[i] = i;
    }
}
int DSU::findel(int x)
{
    if(parent[x] != x) parent[x] = findel(parent[x]);
    return parent[x];
}
void DSU::unite(int x,int y)
{
    int rx = findel(x);
    int ry = findel(y);
    if(rx == ry)return;
    if( rankel[rx] < rankel[ry])
        parent[rx] = ry;
    else if(rankel[rx] > rankel[ry])
        parent[ry] = rx;
    else
    {
        parent[ry] = rx;
        rankel[rx]++;
    }
}
