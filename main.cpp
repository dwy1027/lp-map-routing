#include <vector>
#include <queue>
#include <functional>
#include <limits>
#include <cassert>
#include <iostream>
using Edge=std::pair<int,int>;
int main(){std::vector<std::vector<Edge>> g={{{1,4},{2,1}},{{3,1}},{{1,1},{3,8}}, {}};std::vector<int>d(4,1000000);std::priority_queue<Edge,std::vector<Edge>,std::greater<Edge>> q;d[0]=0;q.push({0,0});while(!q.empty()){auto [cost,u]=q.top();q.pop();if(cost!=d[u])continue;for(auto [v,w]:g[u])if(cost+w<d[v]){d[v]=cost+w;q.push({d[v],v});}}assert(d[3]==3);std::cout<<"Shortest distance: "<<d[3]<<'\n';}
