// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide 宣告 4 列 7 行的二維表格，全部先填 0\n{table} @tts [next] 我們先開一張 4 列 7 行的表格，所有格子預設都是 0 @layout sidebar:55 open:container
    for (int i = 1; i <= 3; ++i) {  //@ @tts [next] 開始一列一列填 | @2 [next] 這一列填完了，看還有沒有下一列 @layout sidebar:55 open:container
        for (int w = 0; w <= 6; ++w) {  //@ @tts [next] 這一列裡，一格一格往右填 | @2 [next] 這一格填完了，看還有沒有下一格 @layout sidebar:55 open:container
            int value = i * 10 + w;  //@ @guide 這一格的值 = 列號 {i} × 10 + 行號 {w} = {value} @tts [next] 列號 {i} 乘 10 加行號 {w}，這一格的值是 {value} @layout sidebar:55 open:container
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} 把 {value} 寫進第 {i} 列第 {w} 行 @tts [next] 把 {value} 寫進第 {i} 列第 {w} 行，[anim]這一格就填好了 @layout pop:table:lightblue
        }
    }
    int corner = table[3][6];  //@ @guide {table[3][6]:orange} 右下角的值是 {corner} @tts [next] 最後看右下角，值是 {corner} @layout pop:table:orange
    std::cout << corner << "\n";  //@ @guide 輸出右下角的值 {corner} @tts [continue] 印出答案 {corner}，程式結束 @layout sidebar:60 open:watch_table
    return 0;
}