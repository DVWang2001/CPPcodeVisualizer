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
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先算出陣列長度 n={n}，這裡是 3 @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide [外層迴圈#blue] i={i} @tts [next] 開始第 {i} 輪，每輪把最大的數推到最右邊 | @2 [next] 又一輪開始，i={i} @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide [內層迴圈#blue] j={j} @tts [next] 從左到右比相鄰兩格，目前比第 {j} 與第 {j+1} 格 | @2 [next] 這一輪繼續，j={j} @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]:orange} {arr[j+1]:lime} @tts [next] 第 {j} 格的 {arr[j]} 比第 {j+1} 格的 {arr[j+1]} 大嗎？ | @2 [next] 比較 {arr[j]} 與 {arr[j+1]} @layout sidebar:50 open:container pop:arr
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換兩格 | @2 [next] 這兩格順序正確，不交換 @layout sidebar:50 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide [初始陣列#blue] {arr} @tts [next] 準備好陣列 arr={arr}，要來排序 @layout sidebar:50 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫排序#blue] {arr} @tts [step-in] 呼叫 bubbleSort，把 arr 傳進去排序 @layout sidebar:50 open:container callgraph
    cout << "排序後：";   //@ @guide {arr} @tts [next] 排序結束，輸出結果 @layout sidebar:50 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出每個元素 @layout sidebar:50 open:container
    cout << endl;   //@ @guide {arr} @tts [next] 換行，排序完成 @layout sidebar:50 open:container
    return 0;   //@ @guide {arr} @tts [continue] 程式結束 @layout sidebar:50 open:container
}