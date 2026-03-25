#include"graph.h"
#include"lemma3.3.h"
#include<cmath>
#include<queue>
int k,t;
int n,m;
long long lgn;
double log_n;
using std::cin;
using std::cout;
using std::endl;
std::vector<long long> d;
std::vector<int> complete;
graph ver(n,m);
void initialize(){
	lgn=std::log2((double)n);
    log_n = std::log2((double)n);
    double k_val = std::cbrt(log_n);
    k=std::max(1, (int)std::floor(k_val));
    double t_val = std::pow(log_n, 2.0 / 3.0);
    t=std::max(1, (int)std::floor(t_val));
    //cout<<"!!!"<<log_n<<' '<<k<<' '<<t<<endl;
}
std::pair<std::vector<int>,std::vector<int>> FindPivots(long long B,std::vector<int> S){
	if (S.empty()) return {{}, {}};
	std::vector<int> W0;
	std::vector<std::vector<int>> W(k+1);
	std::unordered_map<int,int> fa,tol;
	for(auto q:S)fa[q]=q,tol[q]++,W0.push_back(q),W[0].push_back(q);
	for(int i=1;i<=k;i++){
		for(int j=0;j<W[i-1].size();j++){
			int v=W[i-1][j];
			for(int num=ver.head[v];num>0;num=ver.e[num].nxt){
				edge tmp=ver.e[num];
				if(d[v]+tmp.w<=d[tmp.to]){
					d[tmp.to]=d[v]+tmp.w;
					if(d[v]+tmp.w<B&&fa.find(tmp.to)==fa.end()){
						W[i].push_back(tmp.to);
						W0.push_back(tmp.to);
						fa[tmp.to]=fa[v],tol[fa[v]]++;
					}
				}
			}
		}if(W0.size()>k*S.size()){
			return {S,W0};
		}
		if(W[i].empty()) break;
	}std::vector<int>P;
	for (int s : S) {
        if (tol[s] >= k) {
            P.push_back(s);
        }
    }return {P,W0};
}
std::pair<long long,std::vector<int>> BaseCase(long long B,std::vector<int> S){
	if(S.size()!=1)return {B,{}};
	int st=S[0];
	std::unordered_map<int,int> vis;
	std::vector<int> U0;
	long long maxn=0;
	std::priority_queue<std::pair<long long,int>> heap;
	heap.push({-d[st],st});
	while(heap.size()&&U0.size()<k+1){
		int u=heap.top().second,w=-heap.top().first;
		heap.pop();
		if(vis.find(u)!=vis.end()||-w>d[u]||d[u]>B)continue;
		U0.push_back(u);
		maxn=std::max(maxn,d[u]);
		vis[u]=1;
		for(int i=ver.head[u];i>0;i=ver.e[i].nxt){
			edge tmp=ver.e[i];
			if(d[u]+tmp.w<=d[tmp.to]&&d[u]+tmp.w<B){
				d[tmp.to]=d[u]+tmp.w;
				heap.push({-d[tmp.to],tmp.to});
			}
		}
	}//cout<<k<<' '<<U0.size()<<endl;
	if(U0.size()<=k){
		return {B,U0};
	}std::vector<int> U;
	maxn=d[U0.back()];
	
	for (int i=0;i<(int)U0.size()-1;i++){
        U.push_back(U0[i]);
    }return {maxn,U};
}
std::pair<long long,std::vector<int>> BMSSP(int l,long long B,std::vector<int> S){
	//cout<<l<<' '<<S.size()<<endl;
	if(l==0)return BaseCase(B,S);
	int C=1<<(l*t);
	std::pair<std::vector<int>,std::vector<int>> T=FindPivots(B,S);
	std::vector<int> P=T.first,W=T.second,U;
	std::unordered_map<int, bool> relaxed; 
	lemma D(1<<((l-1)*t),B);
	long long B0=1e15,BL=B;
	for(auto x:P)D.insert(x,d[x]),B0=std::min(B0,d[x]);
	/*for(auto x : W) {
        if(d[x] < B0) {
            U.push_back(x);
            if(!relaxed[x]) {
                relaxed[x] = true;
                for(int num=ver.head[x]; num>0;num=ver.e[num].nxt){
                    edge& tt = ver.e[num];
                    if(d[x]+tt.w < d[tt.to]) {
                        d[tt.to] = d[x]+tt.w;
                        if(d[tt.to] < B) D.insert(tt.to, d[tt.to]);
                    }
                }
            }
        }
    }*/
	for(int cn=1;!D.empty()&&U.size()<k*C;cn++){
		std::pair<long long,std::vector<int>> tmp=D.pull();
		if(tmp.second.empty())break;
		std::pair<long long,std::vector<int>> now=BMSSP(l-1,tmp.first,tmp.second);
		//cout<<l<<' '<<tmp.first<<' '<<tmp.second.size()<<endl;
		BL=now.first;
		for(auto ct:now.second){
			U.push_back(ct);
		}std::vector<std::pair<int,long long>>K;
		for(auto i:now.second){
			for(int num=ver.head[i];num>0;num=ver.e[num].nxt){
				edge tt=ver.e[num];
				if(d[i]+tt.w<=d[tt.to]){
					d[tt.to]=d[i]+tt.w;
					if(d[tt.to]<B&&d[tt.to]>=tmp.first){
						D.insert(tt.to,d[tt.to]);
					}if(d[tt.to]<tmp.first){
						K.push_back({tt.to,d[tt.to]});
					}
				}
			}
		}for(auto u:tmp.second){
			if(d[u]<tmp.first&&d[u]>=now.first){
				K.push_back({u,d[u]});
			}
		}if(!K.empty())D.batch_prepend(K,0,K.size()-1);
	}
	if(D.empty())BL=B;
	for(auto i:W){
		if(d[i]<BL&&!relaxed[i]){
			U.push_back(i);
			for(int num=ver.head[i]; num>0; num=ver.e[num].nxt) {
	            if(d[i]+ver.e[num].w < d[ver.e[num].to])
                	d[ver.e[num].to] = d[i]+ver.e[num].w;
            }
		}
	}
	return {BL,U};
}
int main(){
	int s;
	cin>>n>>m>>s;
	ver.set(n,m);
	for(int i=0;i<=n;i++)d.push_back(1e15);
	d[s]=0;
	initialize();
	//cout<<t<<endl<<k<<endl;
	for(int i=1;i<=m;i++){
		int a,b;
		long long c;
		cin>>a>>b>>c;
		ver.add(a,b,c);
	}int l_max = ceil(log_n / (double)t);
	std::vector<int> S = {s};
	std::pair<long long, std::vector<int>> result = BMSSP(l_max,1e15, S);
	for(int i=1;i<=n;i++){
		cout<<d[i]<<' ';
	}
} 
