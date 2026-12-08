// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide {table} @tts [next] 先建一張 4 列 7 行的表，全部先填 0 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= 3; ++i) {  //@ @guide 外層迴圈：一列一列往下填 @tts [next] 開始一列一列填 | @2 [next] 這一列填完了，看還有沒有下一列 @layout sidebar:55 open:container close:locals
        for (int w = 0; w <= 6; ++w) {  //@ @guide 內層迴圈：這一列的每一格 @tts [next] 開始填這一列的每一格 | @2 [next] 這一格填完了，看還有沒有下一格 @layout sidebar:55 open:container close:locals
            int value = i * 10 + w;  //@ @guide {value} @tts [next] 這格的值是 i 乘 10 再加 w，也就是 {value} @layout sidebar:55 open:container close:locals
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} @tts [next] 把 {value} 寫進第 {i} 列第 {w} 格 @layout sidebar:55 open:container close:locals
        }
    }
    int corner = table[3][6];  //@ @guide {corner} @tts [next] 最後把右下角那一格，也就是第 3 列第 6 行的值，存進 corner @layout sidebar:55 open:container close:locals
    std::cout << corner << "\n";  //@ @guide {corner} @tts [next] 把 corner 輸出，答案是 {corner} @layout sidebar:55 open:container close:locals
    return 0;  //@ @guide @tts [continue] 程式結束 @layout sidebar:55 open:container close:locals
}