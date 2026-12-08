// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide {table} @tts [next] 先建一張 4 列 7 行的表，全部初始化為 0 @layout sidebar:55 open:container
    for (int i = 1; i <= 3; ++i) {  //@ @guide {i} @tts [next] 外層迴圈開始，從第 1 列 i={i} 往下填 | @2 [next] 這一列填完了，看還有沒有下一列 i={i} @layout sidebar:55 open:container
        for (int w = 0; w <= 6; ++w) {  //@ @guide {w} @tts [next] 內層迴圈開始，處理第 w={w} 欄 | @2 [next] 這一欄填完了，看還有沒有下一欄 w={w} @layout sidebar:55 open:container
            int value = i * 10 + w;  //@ @guide {value} @tts [next] 算出這一格的值：i={i}，w={w}，所以 value={value} @layout sidebar:55 open:container
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} @tts [next] 把 value={value} 寫進 table[{i}][{w}] @layout sidebar:55 open:container pop:table:lightblue
        }
    }
    int corner = table[3][6];  //@ @guide {corner} @tts [next] 迴圈結束，取出右下角那一格：table[3][6] = {corner} @layout sidebar:55 open:container
    std::cout << corner << "\n";  //@ @guide {corner} @tts [next] 把答案印出來：{corner} @layout sidebar:40 open:container
    return 0;  //@ @tts [next] main 函式結束，回傳 0 @layout sidebar:20 close:container
}  //@ @tts [continue] 程式跑完了 @layout sidebar:0 close:container