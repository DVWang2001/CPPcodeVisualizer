// 教案：泡沫排序（Bubble Sort）—— 相鄰兩個比一比，比錯順序就交換
//
// 核心動作只有一個：從左走到右，每次看相鄰兩格，前面比後面大就交換。
// 走完一輪，最大的數字一定會被「推」到最右邊；走 n 輪整個陣列就排好了。
// 陣列故意用 3 個數字，走一輪半就能看完一次交換、一次不交換、排序完成。
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度存進 n，這裡 n 是 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide [外層迴圈#blue] i={i} @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide [內層迴圈#blue] j={j} @tts [next] 從左開始比，目前比到第 {j} 格 | @2 [next] 這一輪走完了，看還有沒有下一輪 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]:orange} {arr[j + 1]:lime} @tts [next] 比較第 {j} 格 {arr[j]} 跟第 {j+1} 格 {arr[j+1]}，前面比後面大嗎 | @2 [next] 這次不交換，繼續往右走 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j + 1]:lightblue} @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換兩格 @layout pop:arr:lightblue
            }
        }
    }   //@ @guide [泡沫排序完成] {arr} @tts [next] 外層迴圈結束，陣列已排好 @layout sidebar:50 open:container
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide {arr} @tts [next] 準備要排序的陣列是 {arr} @layout sidebar:50 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫泡沫排序#blue] {arr} @tts [step-in] 呼叫 bubbleSort，進去看排序過程 @layout sidebar:50 open:container,callgraph
    cout << "排序後：";   //@ @tts [next] 排序結束，開始輸出結果 @layout sidebar:30 close:container
    for (int x : arr) cout << x << " ";   //@ @tts [next] 逐個印出陣列裡的數字 @layout sidebar:30 close:container
    cout << endl;   //@ @tts [next] 換行 @layout sidebar:30 close:container
    return 0;   //@ @tts [continue] 程式結束 @layout sidebar:30 close:container
}