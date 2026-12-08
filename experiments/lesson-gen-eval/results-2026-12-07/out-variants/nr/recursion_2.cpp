#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {               //@ @guide [base case#green] n={n} @tts [next] 進入 fib，n={n}。n 小於等於 1，直接回傳 n。 | @2 [next] 再次進入，n={n}，直接回傳 @layout sidebar:50 open:callgraph,container close:locals
        result = n;             //@ @guide result = {n} @tts [next] 把 n 賦給 result，result={n} @layout sidebar:50 open:callgraph,container close:locals
        return result;          //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
    }
    if (memo[n] >= 0) {         //@ @guide [查表命中#blue] memo[{n}]={memo[n]} @tts [next] memo[{n}] 已經有值 {memo[n]}，直接查表回傳。 | @2 [next] memo[{n}]={memo[n]}，直接查表回傳 @layout sidebar:50 open:callgraph,container close:locals
        result = memo[n];       //@ @guide result = memo[{n}] = {memo[n]} @tts [next] 把 memo[{n}]={memo[n]} 賦給 result @layout sidebar:50 open:callgraph,container close:locals
        return result;          //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result}，來自記憶表 @layout sidebar:50 open:callgraph,container close:locals
    }
    int a = fib(n - 1);         //@ @guide [左子問題#orange] fib({n-1}) @tts [step-in] 先算左邊的子問題 fib({n-1}) | @2 [step-in] 回到 fib({n})，左邊算完了，繼續算右邊 @layout sidebar:50 open:callgraph,container close:locals
    int b = fib(n - 2);         //@ @guide [右子問題#orange] fib({n-2}) @tts [step-in] 再算右邊的子問題 fib({n-2}) | @2 [step-in] 右邊也算完了，兩邊結果都有了 @layout sidebar:50 open:callgraph,container close:locals
    result = a + b;             //@ @guide [合併結果#lightblue] fib({n}) = {a} + {b} = {result} @tts [next] 左邊 {a} 加右邊 {b}，fib({n}) = {result} @layout sidebar:50 open:callgraph,container close:locals
    memo[n] = result;           //@ @guide [寫進 memo#lime] memo[{n}] = {result} @tts [next] 把 fib({n}) = {result} 寫進 memo[{n}]，以後直接查表 @layout sidebar:50 open:callgraph,container close:locals
    return result;              //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
}
int main() {
    int total = fib(6);         //@ @guide [主呼叫#red] fib(6) @tts [step-in] 從 main 呼叫 fib(6)，開始遞迴 @layout sidebar:50 open:callgraph,container close:locals
    std::cout << total << std::endl;  //@ @guide [輸出結果#green] total={total} @tts [next] 遞迴全部結束，fib(6) = {total}，輸出答案 @layout sidebar:50 open:callgraph,container close:locals
    return 0;                   //@ @guide [程式結束] @tts [continue] 程式結束 @layout sidebar:50 open:callgraph,container close:locals
}