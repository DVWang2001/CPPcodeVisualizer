// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide [宣告表格#blue] table={table} @tts [next] 先建一張 4 列 7 行的表，全部先填 0 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= 3; ++i) {  //@ @guide [外層迴圈] i={i} @tts [next] 開始一列一列填 | @2 [next] 這一列填完了，看還有沒有下一列
        for (int w = 0; w <= 6; ++w) {  //@ @guide [內層迴圈] w={w} @tts [next] 開始一格一格填 | @2 [next] 這一格填完了，看還有沒有下一格
            int value = i * 10 + w;  //@ @guide {table[i][w]:lightblue} value={value} @tts [next] 算出這一格的值：{value} @layout pop:table:lightblue
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} 寫進這一格 @tts [next] 把 {value} 寫進第 {i} 列第 {w} 格 @layout pop:table:lightblue
        }
    }
    int corner = table[3][6];  //@ @guide {table[3][6]:lightblue} corner={corner} @tts [next] 右下角那一格的值是 {corner} @layout pop:table:lightblue
    std::cout << corner << "\n";  //@ @guide {corner} @tts [next] 把答案印出來：{corner}
    return 0;  //@ @guide [結束] @tts [continue] 表填好了，程式結束 @layout sidebar:60 open:watch_table
}