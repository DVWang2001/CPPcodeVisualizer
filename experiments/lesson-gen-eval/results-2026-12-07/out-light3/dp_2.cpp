// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide [開啟表格] {table} @tts [next] 宣告一張 4 列 7 行的表，全部初始化為 0 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= 3; ++i) {  //@ @tts [next] 開始一列一列填 | @2 [next] 這一列填完了，看還有沒有下一列 @layout open:container
        for (int w = 0; w <= 6; ++w) {  //@ @guide 目前填第 {i} 列 @tts [next] 開始填第 {i} 列，先把最左邊填 1 | @2 [next] 這一列填完了，看還有沒有下一列
            int value = i * 10 + w;  //@ @guide 現在填入的值是 {value} @tts [next] 算出現在要填入的值 {value}
            table[i][w] = value;  //@ @guide {table} @tts [next] 把 {value} 放進第 {i} 列第 {w} 欄
        }
    }
    int corner = table[3][6];  //@ @guide {table} @tts [next] 讀出右下角的值 {corner}
    std::cout << corner << "\n";  //@ @guide {corner} @tts [next] 印出 {corner} \n @layout sidebar:60 open:watch_table
    return 0;  //@ @tts [continue] 程式結束 @layout sidebar:60 open:watch_table
}