#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 教案：泡沫排序（Bubble Sort）—— 相鄰兩個比一比，比錯順序就交換
//
// 核心動作只有一個：從左走到右，每次看相鄰兩格，前面比後面大就交換。
// 走完一輪，最大的數字一定會被「推」到最右邊；走 n 輪整個陣列就排好了。
// 陣列故意用 3 個數字，走一輪半就能看完一次交換、一次不交換、排序完成。
void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 陣列長度是 {n}，我們要把最大的數字推到最右邊 @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪，把目前最大的數往右推 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container close:locals
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 與第 {j+1} 格 @tts [next] 開始比較相鄰兩格，第 {j} 與第 {j+1} 格 | @2 [next] 這一輪比較完了，看還有沒有下一組 @layout sidebar:50 open:container close:locals
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]} 與 {arr[j+1]} 比較 @tts [next] 第 {j} 格的 {arr[j]} 比第 {j+1} 格的 {arr[j+1]} 大嗎？ | @2 [next] 比較完了，看下一組 @layout sidebar:50 open:container close:locals
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]} 與 {arr[j+1]} 交換 @tts [next] {arr[j]} 比較大，交換順序 | @2 [next] 不需要交換，順序已經正確 @layout sidebar:50 open:container close:locals pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};    //@ @guide {arr} @tts [next] 準備好陣列：{arr} @layout sidebar:50 open:container close:locals
    bubbleSort(arr);                //@ @guide {arr} @tts [step-in] 開始泡沫排序，讓我們進入函式看看 @layout sidebar:50 open:container,callgraph close:locals
    cout << "排序後：";             //@ @guide {arr} @tts [next] 排序結束，回到 main，結果是 {arr} @layout sidebar:50 open:container close:locals
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出每個元素：{arr} @layout sidebar:50 open:container close:locals
    cout << endl;                   //@ @guide {arr} @tts [next] 換行，排序完成 @layout sidebar:50 open:container close:locals
    return 0;                       //@ @guide {arr} @tts [continue] 程式結束，最終結果是 {arr} @layout sidebar:60 open:container close:locals
}