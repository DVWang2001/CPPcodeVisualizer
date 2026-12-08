// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide [開啟表格#blue] {table} @tts [next] 我們有一張 4 列 7 行的表格，現在開始填它 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= 3; ++i) {  //@ @guide {table} @tts [next] 開始第一層迴圈，i={i} @layout open:container
        for (int w = 0; w <= 6; ++w) {  //@ @guide {table} @tts [next] 開始第二層迴圈，w={w} @layout open:container
            int value = i * 10 + w;  //@ @guide {value} @tts [next] 算出來的值是 {value} @layout open:container
            table[i][w] = value;  //@ @guide {table} @tts [next] 把 {value} 放進第 {i} 列第 {w} 欄 @layout open:container pop:table
        }
    }
    int corner = table[3][6];  //@ @guide {corner} @tts [next] 最後算出來的角落值是 {corner} @layout open:container
    std::cout << corner << "\n";  //@ @tts [continue] 印出來，教案結束 @layout sidebar:60 open:watch_table
    return 0;  //@ @tts [continue] 程式結束 @layout sidebar:0
}