#pragma once
#include <iostream>
#include<map>
#include<unordered_map>
#include<utility>
#include<vector>
#include<deque>
#include<algorithm>
#include<windows.h>

using std::cin;
using std::cout;
using std::endl;
using std::min;
using std::max;
struct pile;
struct data{
	long long dat;
	int num;
	int v;
	bool operator<(const data& other) const {
        if (dat != other.dat) return dat < other.dat;
        if (num != other.num) return num < other.num;
        return v < other.v;
    }

    bool operator<=(const data& other) const {
        return !(other < *this);
    }

    bool operator>(const data& other) const {
        return other < *this;
    }

    bool operator>=(const data& other) const {
        return !(*this < other);
    }

    bool operator==(const data& other) const {
        return dat == other.dat && num == other.num && v == other.v;
    }
};
struct node{
    std::pair<int,long long> dat;
    node* nxt;
    node* lst;
    pile* belong;
};
struct pile{
    node* head;
    long long maxn;
    int len;
    bool isD1;
};
class lemma{
	public:
	~lemma() {
        clear();
    }
    bool empty(){
    	return hsh.empty();
	}
    void clear() {
        for (pile* p : D0) {
        	node* now=p->head;
        	while(now){
        		node* t=now->nxt;
        		delete now;
        		now=t;
			}delete p;
        }
        D0.clear();
        for (auto& entry : D1) {
        	pile* p=entry.second;
        	node* now=p->head;
        	while(now){
        		node* t=now->nxt;
        		delete now;
        		now=t;
			}delete p;
        }
        D1.clear();
        hsh.clear();
    }
	lemma(int m,long long b=1e9){
    	M=m,B=b;
    	pile* tmp=new pile{nullptr,B,0,1};
    	D1.insert({B,tmp});
	}
	void show(){
		cout<<"SHOW";
		for(auto i:D0){
			pile* ttt=i;
			for(node* j=ttt->head;j!=nullptr;j=j->nxt){
				cout<<j->dat.first<<' '<<j->dat.second<<endl;
			}cout<<"SHOWEND"<<endl;
		}
	} 
	void del(int key){
    	if(hsh.find(key)!=hsh.end()){
    	    node* tmp=hsh[key];
    	    if(tmp->lst)tmp->lst->nxt=tmp->nxt;
			else tmp->belong->head=tmp->nxt;
    	    if(tmp->nxt)tmp->nxt->lst=tmp->lst;
    	    tmp->belong->len--;
    	    /*if(tmp->belong->len==0){
    	    	if(tmp->belong->isD1)
			}*/
	    	///if(release)delete tmp;
    	    hsh.erase(key);
    	    //cout<<"DEL"<<key<<endl;
    	}
	}
	void split(long long v,pile* p){
		//cout<<v<<endl;
    	std::vector<node*> tol;
    	long long maxn=0;
    	for(node* i=p->head;i!=nullptr;i=i->nxt)maxn=std::max(maxn,i->dat.second),tol.push_back(i);
    	if (tol.size() <= 1) return;
    	int midIdx = M/ 2;
    	std::nth_element(tol.begin(), tol.begin() + midIdx, tol.end(), 
        	[](node* a, node* b) { return a->dat.second < b->dat.second; });
    
	    long long mVal = tol[midIdx]->dat.second;
    	for(int i=midIdx;i<tol.size();i++){
			tol[i]->belong=p;
			tol[i]->nxt=(i==tol.size()-1)?nullptr:tol[i+1];
			tol[i]->lst=(i==midIdx)?nullptr:tol[i-1];
		}
    	p->head=tol[midIdx];
    	p->len=tol.size()-midIdx;
    
    	pile* tt=new pile{tol[0],mVal,midIdx,1};
		for (int i = 0; i < midIdx; i++) {
    	    tol[i]->belong = tt;
    	    tol[i]->nxt = (i == midIdx - 1) ? nullptr : tol[i + 1];
    	    tol[i]->lst = (i == 0) ? nullptr : tol[i - 1];
    	}
    	D1[mVal]=tt;
	}
	void insert(int key,long long value){
		//cout<<key<<endl;
		if(hsh.find(key)!=hsh.end()){
    	    node* t1=hsh[key];
    	    if(value>=t1->dat.second)return;
    	    t1->dat.second=value;
   	    	del(key);
    	}
    	auto it=D1.lower_bound(value);
    	node* tmp=new node{{key,value},it->second->head,nullptr,it->second};
    	if(it->second->len>0)it->second->head->lst=tmp;
		it->second->head=tmp;
    	it->second->len++;
    	hsh[key]=tmp;
    	if(it->second->len>M){
    	    split(it->first,it->second);
    	}
	}
	void batch_prepend(std::vector<std::pair<int,long long>>& p,int l,int r){
		/*cout<<"TEST";
		for(auto i:p)cout<<i.first<<' '<<i.second<<endl;
		cout<<"BATCH"<<l<<' '<<r<<endl;
		show();*/
		int size=r-l+1;
		if(r<0)return;
    	if(size<=M){
    	    pile* tmp=new pile{nullptr,0,0,0};
    	    node* tmplst=nullptr;
    	    for(int i=l;i<=r;i++){
    	        if(hsh.find(p[i].first)!=hsh.end()){
    	            if(hsh[p[i].first]->dat.second>p[i].second)del(p[i].first);
    	            else continue;
    	        }
		        node* tmpNode = new node{{p[i].first, p[i].second},nullptr, tmplst,tmp};
    	        if(tmplst)tmplst->nxt=tmpNode;
    	        else tmp->head=tmpNode;
    	        hsh[p[i].first] = tmpNode;
   	        	if(!tmp->head) tmp->head = tmpNode;
        	    tmp->len++;
   	    	    tmplst=tmpNode;
   	    	    tmp->maxn=std::max(tmp->maxn,p[i].second);
        	}if(tmp->len>0)D0.push_front(tmp);
        	else delete tmp;
    	}else{
        	std::nth_element(p.begin()+l, p.begin()+l + size/2, p.begin()+r+1, 
        	    [](std::pair<int,long long>a, std::pair<int,long long>b) { return a.second < b.second; });
        	batch_prepend(p,l+size/2,r);
        	batch_prepend(p,l,l+size/2-1);
    	}
	}
	std::pair<long long,std::vector<int>> pull(){
    	int t=D0.size();
    	int tol=0;
    	std::vector<pile*> piles;
    	while (!D0.empty() && tol < M) {
        	pile* p = D0.front();
        	tol += p->len;
        	piles.push_back(p);
        	D0.pop_front();
        	//cout<<tol<<endl;
    	}
    	if(tol<M){
    	    auto it = D1.begin();
    	    while (it != D1.end() && tol < M) {
				if(it->first == B && it->second->len == 0 && D1.size() > 1) { ++it; continue; }
    	        tol += it->second->len;
    	        piles.push_back(it->second);
       	    	it = D1.erase(it); 
        	}//cout<<"S!"<<D1.size()<<endl;
    	}std::vector<node*> res;
    	for(int i=0;i<piles.size();i++){
    		for(node* j=piles[i]->head;j!=nullptr;j=j->nxt){
    			res.push_back(j);
			}
		}if(D1.empty()){
			pile* tmp=new pile{nullptr,B,0,1};
    		D1.insert({B,tmp});
			return {B,{}};
		}int k = std::min((int)res.size(), M);
    	if (k == 0) return {B,{}};
		std::nth_element(res.begin(), res.begin() + k-1, res.end(), 
    	        [](node*a, node*b) { return a->dat.second < b->dat.second; });
    	std::vector<int> ans;
    	long long maxn=B;
		std::vector<std::pair<int,long long>> remain;
    	for(int i=0;i<res.size();i++){
			if(i<k){
				ans.push_back(res[i]->dat.first);
			}
    		else{
				remain.push_back(res[i]->dat);
				maxn=min(maxn,res[i]->dat.second);
			}del(res[i]->dat.first);
    		//delete res[i];
		}for(auto p:piles)delete p;
		if(!remain.empty())batch_prepend(remain, 0, remain.size() - 1);
		if(D1.empty()){
			pile* tmp=new pile{nullptr,B,0,1};
    		D1.insert({B,tmp});
			return {B,{}};
		}
		//for(auto p:piles)delete p;
		return make_pair(maxn,ans);
	}
	private:
	std::deque<pile*> D0;
	std::map<long long,pile*> D1;
	std::unordered_map<int,node*> hsh;
	int M;
	long long B;
}; 

