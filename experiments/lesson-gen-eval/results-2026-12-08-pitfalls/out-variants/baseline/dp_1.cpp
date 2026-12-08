// 教案：DP 課 ②——兩層迴圈把一張表填滿
// 跟第 ① 課比只多一件事：格子從一列變成一張表，所以編號要兩個（列 i、行 w）。
// 這張表的大小（4 列 7 行）和第 ③ 課的背包表一樣，中間的公式故意寫得很笨。
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide {table} @tts [next] 先建立一張 4 列 7 行的表格，全部初始為 0 @layout sidebar:55 open:container
    for (int i = 1; i <= 3; ++i) {  //@ @guide {i} @tts [next] 外層迴圈開始，列 i={i} | @2 [next] 換下一列，i={i} @layout sidebar:55 open:container
        for (int w = 0; w <= 6; ++w) {  //@ @guide {w} @tts [next] 內層迴圈，行 w={w} | @2 [next] 換下一行，w={w} @layout sidebar:55 open:container
            int value = i * 10 + w;  //@ @guide {value} @tts [next] 算出這一格的值，value={value} @layout sidebar:55 open:container
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} @tts [next] 把 value={value} 寫進 table[{i}][{w}] @layout pop:table sidebar:55 open:container
        }
    }
    int corner = table[3][6];  //@ @guide {corner} {table[3][6]} @tts [next] 讀取右下角格子，corner={corner} @layout sidebar:55 open:container
    std::cout << corner << "\n";  //@ @guide {corner} @tts [next] 印出 corner={corner} @layout sidebar:55 open:container
    return 0;  //@ @tts [continue] 程式結束 @layout sidebar:60 open:watch_table
}  //@ @guide {table} {corner} @tts [continue] main 結束，程式運行完畢 @layout sidebar:60 open:watch_table