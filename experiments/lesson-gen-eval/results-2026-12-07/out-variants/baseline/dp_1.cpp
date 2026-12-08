// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一模一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide {table} @tts [next] 宣告一張 4 列 7 行的表，全部先填 0 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= 3; ++i) {  //@ @guide {i} @tts [next] 外層迴圈開始，列 i 從 1 到 3 | @2 [next] 這一列填完了，看還有沒有下一列 @layout sidebar:50 open:container
        for (int w = 0; w <= 6; ++w) {  //@ @guide {w} @tts [next] 內層迴圈，行 w 從 0 到 6 | @2 [next] 這一行填完了，看還有沒有下一行 @layout sidebar:50 open:container
            int value = i * 10 + w;  //@ @guide {value} @tts [next] 這一格的值是 i 乘 10 加 w，等於 {value} @layout sidebar:50 open:container
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} @tts [next] 把 {value} 寫進第 {i} 列第 {w} 欄，[anim]這一格就填好了 @layout pop:table:lightblue
        }
    }
    int corner = table[3][6];  //@ @guide {table[3][6]:orange} {corner} @tts [next] 取出右下角的格子，[anim]它的值是 {corner} @layout pop:table:orange
    std::cout << corner << "\n";  //@ @guide {corner} @tts [next] 印出答案，應該是 {corner} @layout sidebar:50 open:container
    return 0;  //@ @tts [next] 回傳 0，結束 main
}  //@ @tts [continue] 主程式跑完，自動播放結束 @layout sidebar:60 open:watch_table