// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide [宣告表格#blue] table={table} @tts [next] 先宣告一張 4 列 7 行的表，全部初始化為 0 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= 3; ++i) {  //@ @guide [外層迴圈#green] i={i} @tts [next] 外層迴圈開始，列 i 從 1 開始 | @2 [next] 這一列填完了，換下一列 i={i} @layout sidebar:50 open:container
        for (int w = 0; w <= 6; ++w) {  //@ @guide [內層迴圈#green] i={i} w={w} @tts [next] 內層迴圈開始，行 w 從 0 開始 | @2 [next] 這一行填完了，換下一行 w={w} @layout sidebar:50 open:container
            int value = i * 10 + w;  //@ @guide value={value} @tts [next] 算出這一格的值：i 乘 10 加上 w，等於 {value} @layout sidebar:45 open:container
            table[i][w] = value;  //@ @guide table[{i}][{w}]={value} @tts [next] 把 {value} 寫進第 {i} 列第 {w} 行 @layout sidebar:45 open:container pop:table
        }
    }
    int corner = table[3][6];  //@ @guide corner={corner} @tts [next] 讀出右下角那一格：第 3 列第 6 行，值是 {corner} @layout sidebar:40 open:container
    std::cout << corner << "\n";  //@ @guide @tts [next] 把答案印出來：{corner} @layout sidebar:30 close:container
    return 0;  //@ @guide @tts [continue] 程式結束 @layout sidebar:30 close:container
}