#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;

int main(int argc, char* argv[]) {
    // 默认参数：n=100, m=200, s=1, max_w=1000
    freopen("TE.txt","w",stdout) ;
    int n = (argc > 1) ? atoi(argv[1]) : 50;
    int m = (argc > 2) ? atoi(argv[2]) : 100;
    int s = (argc > 3) ? atoi(argv[3]) : 1;
    int max_w = 1000;

    mt19937 rng(1337); // 固定种子以便复现，正式测试可改为 random_device{}()
    uniform_int_distribution<int> dist_node(1, n);
    uniform_int_distribution<int> dist_weight(0, max_w);

    cout << n << " " << m << " " << s << endl;

    // 1. 先生成一个生成树，确保源点大概率能到达各点（可选）
    for (int i = 2; i <= n; ++i) {
        int u = uniform_int_distribution<int>(1, i - 1)(rng);
        cout << u << " " << i << " " << dist_weight(rng) << endl;
    }

    // 2. 生成剩余的边
    for (int i = 0; i < m - (n - 1); ++i) {
        int u = dist_node(rng);
        int v = dist_node(rng);
        // 避免自环可以加判断，但你的代码应该能处理
        cout << u << " " << v << " " << dist_weight(rng) << endl;
    }

    return 0;
}
