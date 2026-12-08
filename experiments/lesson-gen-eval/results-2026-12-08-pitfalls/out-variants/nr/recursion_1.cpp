#include <iostream>
#include <vector>

// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {        //@ @guide [base case#green] n={n} @tts [next] n 小於等於 1，直接回傳 n，這是遞迴的終止條件 @layout sidebar:50 open:callgraph close:container
        result = n;      //@ @guide result={n} @tts [next] 把 n 存進 result @layout sidebar:50 open:callgraph close:container
        return result;   //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph close:container
    }
    if (memo[n] >= 0) {  //@ @guide [記憶化命中#blue] memo[{n}]={memo[n]} @tts [next] memo[{n}] 已經有值了，直接查表，不用再展開 @layout sidebar:50 open:callgraph close:container
        result = memo[n];//@ @guide result={memo[n]} @tts [next] 把查表的結果 {memo[n]} 存進 result @layout sidebar:50 open:callgraph close:container
        return result;   //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph close:container
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#red] fib({n-1}) @tts [step-in] 先算左邊的子問題 fib({n-1}) @layout sidebar:50 open:callgraph close:container
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#red] fib({n-2}) @tts [step-in] 再算右邊的子問題 fib({n-2}) @layout sidebar:50 open:callgraph close:container
    result = a + b;      //@ @guide result={a}+{b}={result} @tts [next] 把兩邊的答案加起來，result = {a} + {b} = {result} @layout sidebar:50 open:callgraph close:container
    memo[n] = result;    //@ @guide memo[{n}]={result} @tts [next] 把結果記進 memo[{n}]，以後直接查表 @layout sidebar:50 open:callgraph close:container
    return result;       //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph close:container
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫#blue] fib(6) @tts [step-in] 從 main 呼叫 fib(6)，進入遞迴 @layout sidebar:50 open:callgraph close:container
    std::cout << total << std::endl;  //@ @guide total={total} @tts [next] 印出答案 total={total} @layout sidebar:50 open:callgraph close:container
    return 0;            //@ @guide @tts [continue] 程式結束 @layout sidebar:50 open:callgraph close:container
}