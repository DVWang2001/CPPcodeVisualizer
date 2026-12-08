// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide {table} @tts [next] 先建立一張 4 列 7 行的表，全部初始化為 0 @layout sidebar:55 open:container close:locals

    for (int i = 1; i <= 3; ++i) {  //@ @guide {i} @tts [next] 外層迴圈開始，列編號 i 從 1 開始 | @2 [next] 檢查列條件，i={i} @layout sidebar:55 open:container
        for (int w = 0; w <= 6; ++w) {  //@ @guide {i} {w} @tts [next] 內層迴圈開始，行編號 w 從 0 開始 | @2 [next] 檢查行條件，w={w} @layout sidebar:55 open:container
            int value = i * 10 + w;  //@ @guide {value} @tts [next] 這一格的值等於 i 乘 10 加 w，也就是 {value} @layout sidebar:55 open:container
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} {table} @tts [next] 把 {value} 寫進表格的第 {i} 列第 {w} 欄 @layout sidebar:55 open:container pop:table
        }
    }

    int corner = table[3][6];  //@ @guide {corner} {table[3][6]:lightblue} @tts [next] 取出右下角那一格 table[3][6]，值是 {corner} @layout sidebar:55 open:container pop:table
    std::cout << corner << "\n";  //@ @guide {corner} @tts [next] 把答案印出來：{corner} @layout sidebar:50 open:container
    return 0;  //@ @tts [next] main 函式結束，回傳 0 @layout sidebar:40 open:watch_table
}  //@ @tts [continue] 程式執行完畢 @layout sidebar:40 open:watch_table