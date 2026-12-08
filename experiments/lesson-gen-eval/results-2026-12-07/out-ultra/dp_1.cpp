// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @tts [next] 我們先宣告一張 4 列 7 行的表，全部先填 0 @layout sidebar:55 open:container
    for (int i = 1; i <= 3; ++i) {  //@ @tts [next] 開始一列一列填 | @2 [next] 這一列填完了，看還有沒有下一列 @layout sidebar:55 open:container
        for (int w = 0; w <= 6; ++w) {  //@ @tts [next] 這一列裡，一格一格往右填 | @2 [next] 這一格填完了，看還有沒有下一格 @layout sidebar:55 open:container
            int value = i * 10 + w;  //@ @guide 算出這一格的值：{value} @tts [next] 這一格的值是 列號乘 10 加行號，等於 {value} @layout sidebar:55 open:container
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} 寫進第 {i} 列第 {w} 行 @tts [next] 把 {value} 寫進第 {i} 列第 {w} 行 [anim]這就是這一格的答案 @layout pop:table:lightblue
        }
    }
    int corner = table[3][6];  //@ @guide 取出右下角的值：{corner} @tts [next] 最後取出右下角的值，是 {corner} @layout sidebar:55 open:container
    std::cout << corner << "\n";  //@ @tts [continue] 輸出答案，程式結束 @layout sidebar:60 open:watch_table
    return 0;
}