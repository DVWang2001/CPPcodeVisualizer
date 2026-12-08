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
    int n = arr.size();         //@ @guide n={n} @tts [next] 先把陣列長度存進 n，這次要排 {n} 個數字 @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {  //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪，把最大的數推到最右邊 | @2 [next] 這一輪結束，看還有沒有下一輪
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide 內層迴圈：從左到右比相鄰兩格 @tts [next] 開始這一輪的比較，從第 {j} 格開始 | @2 [next] 這一輪比完了，看還有沒有下一格
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]} 與 {arr[j+1]} 比較 @tts [next] 第 {j} 格 {arr[j]} 跟第 {j+1} 格 {arr[j+1]} 比一比，前面比較大嗎 | @2 [next] 比完了，看還有沒有下一組
                swap(arr[j], arr[j + 1]);  //@ @guide {arr} @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換兩格 | @2 [next] 不用交換，繼續往右走
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide {arr} @tts [next] 準備要排序的陣列，目前是 {arr} @layout sidebar:60 open:container close:locals
    bubbleSort(arr);              //@ @guide {arr} @tts [step-in] 開始泡沫排序，進入 bubbleSort 函式看看 | @2 [next] 排序結束，回到 main
    cout << "排序後：";           //@ @tts [next] 印出標題
    for (int x : arr) cout << x << " ";  //@ @guide {arr} @tts [next] 逐一印出排序後的結果 | @2 [next] 印完了
    cout << endl;                 //@ @tts [next] 換行
    return 0;                     //@ @tts [continue] 泡沫排序教案結束 @layout sidebar:60 open:watch_table close:container
}