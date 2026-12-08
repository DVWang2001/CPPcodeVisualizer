// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide [宣告表格#blue] table={table} @tts [next] 先建一張 4 列 7 行的表，全部填 0 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= 3; ++i) {  //@ @guide [外層迴圈#blue] i={i} @tts [next] 外層迴圈開始，列 i={i} | @2 [next] 這一列填完了，看還有沒有下一列 @layout sidebar:55 open:container
        for (int w = 0; w <= 6; ++w) {  //@ @guide [內層迴圈#blue] i={i} w={w} @tts [next] 內層迴圈開始，行 w={w} | @2 [next] 這一行填完了，看還有沒有下一行 @layout sidebar:55 open:container
            int value = i * 10 + w;  //@ @guide value={value} @tts [next] 算出這一格的值：i×10＋w ＝ {value} @layout sidebar:55 open:container
            table[i][w] = value;  //@ @guide table={table} {table[i][w]:lightblue} @tts [next] 把 {value} 寫進第 {i} 列第 {w} 格 @layout sidebar:55 open:container pop:table:lightblue
        }
    }
    int corner = table[3][6];  //@ @guide corner={corner} @tts [next] 把右下角那一格（第 3 列第 6 行）的值存進 corner @layout sidebar:55 open:container
    std::cout << corner << "\n";  //@ @guide corner={corner} @tts [next] 把 corner 印出來 @layout sidebar:55 open:container
    return 0;  //@ @guide @tts [continue] 程式結束 @layout sidebar:55 open:container
}