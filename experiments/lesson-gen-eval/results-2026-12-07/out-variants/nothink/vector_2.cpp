#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度記下來，n 等於 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪，把最大的數推到最右邊 | @2 [next] 又一輪開始，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：第 {j} 次比較 @tts [next] 開始比較相鄰兩格，目前看第 {j} 格和第 {j+1} 格 | @2 [next] 這一輪比完了，看還有沒有下一組 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]} {arr[j+1]} @tts [next] 第 {j} 格是 {arr[j]}，第 {j+1} 格是 {arr[j+1]}，前面比後面大嗎？ | @2 [next] 比較完，繼續往右走 @layout sidebar:50 open:container
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]} {arr[j+1]} @tts [next] 前面比後面大，交換兩格 | @2 [next] 不用交換，繼續往右走 @layout sidebar:50 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide [初始陣列#green] {arr} @tts [next] 陣列目前是 {arr}，我們來泡沫排序 @layout sidebar:55 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫排序#blue] {arr} @tts [step-in] 開始排序，進入 bubbleSort 函式 @layout sidebar:50 open:container,callgraph
    cout << "排序後：";   //@ @guide {arr} @tts [next] 排序結束，回到 main，印出結果 @layout sidebar:50 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 逐個印出陣列裡的數字 @layout sidebar:50 open:container
    cout << endl;   //@ @guide {arr} @tts [next] 換行，排序完成 @layout sidebar:50 open:container
    return 0;   //@ @guide {arr} @tts [continue] 程式結束，最終結果是 {arr} @layout sidebar:50 open:container
}