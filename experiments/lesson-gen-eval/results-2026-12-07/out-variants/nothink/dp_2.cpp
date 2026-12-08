#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> table(4, std::vector<int>(7, 0));  //@ @guide {table} @tts [next] 先建一張 4 列 7 行的表，全部先填 0 @layout sidebar:55 open:container close:locals
    for (int i = 1; i <= 3; ++i) {  //@ @guide 外層迴圈：一列一列往下填 @tts [next] 開始一列一列填 | @2 [next] 這一列填完了，看還有沒有下一列 @layout sidebar:55 open:container
        for (int w = 0; w <= 6; ++w) {  //@ @guide 內層迴圈：這一列從左到右填 @tts [next] 開始填這一列 | @2 [next] 這一行填完了，看還有沒有下一格 @layout sidebar:55 open:container
            int value = i * 10 + w;  //@ @guide {value} @tts [next] 這一格的值等於列號乘 10 再加行號 @layout sidebar:55 open:container
            table[i][w] = value;  //@ @guide {table[i][w]:lightblue} @tts [next] 把這個值寫進第 {i} 列第 {w} 行 @layout sidebar:55 open:container pop:table:lightblue
        }
    }
    int corner = table[3][6];  //@ @guide {corner} @tts [next] 最後把右下角那一格拿出來 @layout sidebar:55 open:container
    std::cout << corner << "\n";  //@ @guide {corner} @tts [next] 把答案印出來 @layout sidebar:55 open:container
    return 0;  //@ @guide @tts [continue] 程式結束 @layout sidebar:55 open:container
}