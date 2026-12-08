#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide {table} @tts [next] 先建立一張 4 列 7 行的表，全部先填 0 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= 3; ++i) {  //@ @guide 外層迴圈：一列一列往下填 @tts [next] 開始一列一列填 | @2 [next] 這一列填完了，看還有沒有下一列
        for (int w = 0; w <= 6; ++w) {  //@ @guide 內層迴圈：這一列從左到右填 @tts [next] 開始填這一列 | @2 [next] 這一格填完了，看還有沒有下一格
            int value = i * 10 + w;  //@ @guide {value} @tts [next] 算出這一格的值：i 乘 10 再加上 w，等於 {value}
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} @tts [next] 把 {value} 寫進第 {i} 列第 {w} 欄 @layout pop:table:lightblue
        }
    }
    int corner = table[3][6];  //@ @guide {corner} @tts [next] 最後讀出右下角那一格，等於 {corner}
    std::cout << corner << "\n";  //@ @guide @tts [next] 把答案印出來
    return 0;  //@ @guide @tts [next] 程式結束 @layout sidebar:60 open:watch_table
}