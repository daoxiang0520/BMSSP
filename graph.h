#pragma once
#include<vector>
struct edge{
	int nxt,to,w;
};
class graph{
	public:
		graph(int N,int M):n(N),m(M),head(N+1){
			//head.clear();
			e.push_back(edge{0,0,0});
		}
		~graph()=default;
		void set(int N,int M){
			n=N,m=M;
			head.assign(N+1,0);
		}
		void add(int a,int b,int _w){
			e.push_back(edge{head[a],b,_w});
			head[a]=e.size()-1;
		}
	public:
		int n,m;
		std::vector<edge> e;
		std::vector<int> head;
}; 
