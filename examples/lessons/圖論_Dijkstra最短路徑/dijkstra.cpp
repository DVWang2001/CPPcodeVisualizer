// 教案：Dijkstra 最短路徑（逐輪填表）
// 圖是無向加權圖，六個節點。學生要填的是「每一輪確定一個節點之後，各點的暫定距離」——
// 也就是課本上那張 Dijkstra 表。考的是過程，不是只有最後答案。
#include <iostream>
#include <vector>

int main() {
    const int N = 6; //@ @tts [next] 這張圖有六個點
    const int INF = 99;  // 刻意用 99 而不是 INT_MAX：表格裡要看得懂 //@ @tts [next] 用九十九代表還沒走到，表格裡比較好讀

    // 無向圖的鄰接矩陣，邊從測資讀進來。0 表示沒有邊。
    // 測資：第一行是邊數 m，接著 m 行「端點 端點 邊長」
    std::vector<std::vector<int>> w(N, std::vector<int>(N, 0)); //@ @tts [next] 這是鄰接矩陣：第幾列第幾欄就是哪兩個點之間的邊長。先全部填零，零表示沒有邊
    int m = 0; //@ @tts [next] 邊從測資讀進來
    std::cin >> m; //@ @tts [next] 第一個數字是總共有幾條邊
    for (int k = 0; k < m; ++k) { //@ @tts [next] 接著一條一條讀 | @2 [next]
        int a, b, c; std::cin >> a >> b >> c; //@ @tts [next] 每條邊給兩個端點和邊長 | @2 [next]
        w[a][b] = w[b][a] = c; //@ @guide 讀進一條邊：{a} 到 {b}，長度 {c}\n{w} @tts [next] 無向圖，兩個方向都填上同一個邊長 | @2 [next]
    }


    std::vector<int> dist(N, INF); //@ @tts [next] 一開始每個點的距離都先記成九十九，也就是還沒走到
    std::vector<int> done(N, 0); //@ @tts [next] 也還沒有任何點確定
    dist[0] = 0; //@ @tts [next] 起點零到自己的距離是零

    // 每確定一個節點就存一列，最後就是「輪數 × 節點」的 Dijkstra 表
    std::vector<std::vector<int>> table; //@ @tts [next] 準備一張空表，每一輪結束存一列

    for (int step = 0; step < N; ++step) { //@ @tts [next] 總共做六輪，每一輪確定一個點 | @2 [next]
        int u = -1; //@ @guide 第 {step} 輪：要從還沒確定的點裡挑距離最小的\n{w}\n{dist}\n{done} @tts [next] 每一輪先挑出目前最近的點 @layout open:container graph:w,dist,done,99
        for (int v = 0; v < N; ++v) { //@ @tts [next] 一個一個看還沒確定的點 | @2 [next]
            if (!done[v] && (u == -1 || dist[v] < dist[u])) u = v; //@ @tts [next] 誰的距離比較小，就先記住誰；一樣近的話留編號小的 | @2 [next]
        }
        done[u] = 1; //@ @guide 這一輪確定的是節點 {u}，它的最短距離就是 {dist[u]}，之後不會再變\n{dist[u]:lightblue}\n{w}\n{dist}\n{done} @tts [next] 這個點的距離從現在起定案

        for (int v = 0; v < N; ++v) { //@ @guide 用剛確定的 {u} 去鬆弛它的鄰居\n{w}\n{dist}\n{done} @tts [next] 看看繞過這個點會不會更近
            if (w[u][v] != 0 && !done[v] && dist[u] + w[u][v] < dist[v]) { //@ @tts [next] 要有邊、還沒確定、而且繞過去比較短，才會更新 | @2 [next]
                dist[v] = dist[u] + w[u][v]; //@ @guide 找到更短的路：到 {v} 改成 {dist[v]}\n{w[u][v]:red}\n{w}\n{dist}\n{done} @tts [next] 更新這一格
            }
        }
        table.push_back(dist); //@ @guide 第 {step} 輪結束，把這一列存進表：{dist}\n{w}\n{done} @tts [continue] 第一輪做完，這一列記進表裡。後面五輪的做法都一樣：挑最近的點、確定它、用它更新鄰居。接下來換大家在手機上把整張表填出來
    }

    std::cout << "0 到各點的最短距離：";
    for (int v = 0; v < N; ++v) std::cout << dist[v] << " ";
    std::cout << "\n"; //@ @guide 六輪都結束了，完整的 Dijkstra 表是 {table} @tts [next] 請在手機填出整張表 @layout sidebar:52 open:live_quiz close:container
    return 0; //@ @tts [continue] 教案播放完畢
}

// 隨機測資腳本（🎲 按鈕用：圖的形狀固定、九條邊的長度各自隨機；放檔尾才不會擠動上面的行號）
// 長度上限 15：最長的最短路徑不超過 5 × 15 = 75，不會撞到代表「還沒走到」的 99
// @random m = 9
// @random print m
// @random e0 = 1..15
// @random print 0 1 e0
// @random e1 = 1..15
// @random print 0 2 e1
// @random e2 = 1..15
// @random print 0 5 e2
// @random e3 = 1..15
// @random print 1 2 e3
// @random e4 = 1..15
// @random print 1 3 e4
// @random e5 = 1..15
// @random print 2 3 e5
// @random e6 = 1..15
// @random print 2 5 e6
// @random e7 = 1..15
// @random print 3 4 e7
// @random e8 = 1..15
// @random print 4 5 e8
