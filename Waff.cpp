#include <iostream>
#include <algorithm>
#include <vector>

int main() {
    // 最佳化輸入輸出速度
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // 讀取兩種口味的烘烤時間 T1, T2
    int t1, t2;
    if (!(std::cin >> t1 >> t2)) return 0;

    // 讀取訂單數量 M
    int m;
    std::cin >> m;

    // 紀錄兩台鬆餅機各自的完工時間點
    int machine1_free_at = 0;
    int machine2_free_at = 0;

    for (int i = 0; i < m; ++i) {
        int flavor;
        std::cin >> flavor;

        // 根據口味編號判斷該訂單需要的時間
        int current_waffle_time = (flavor == 1) ? t1 : t2;

        // 依照訂單順序，優先放入較早空閒的機器
        // 來源指出：葛瑞斯操作熟練，放入與取出時間忽略不計 [1]
        if (machine1_free_at <= machine2_free_at) {
            machine1_free_at += current_waffle_time;
        } else {
            machine2_free_at += current_waffle_time;
        }
    }

    // 最終完成所有訂單的時間為兩台機器最後完工時間的較大者 [1, 2]
    std::cout << std::max(machine1_free_at, machine2_free_at) << std::endl;

    return 0;
}