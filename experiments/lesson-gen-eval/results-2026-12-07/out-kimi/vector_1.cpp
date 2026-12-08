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
    int n = arr.size();  //@ @guide {n} @tts [next] 進入泡沫排序函式，先取得陣列長度 n，等於 {n} @layout sidebar:50 open:callgraph,locals
    for (int i = 0; i < n; i++) {  //@ @guide {i} @tts [next] 開始外層迴圈，每一輪都會把目前最大的數字推到右邊 | @2 [next] 這一輪結束，看看還有沒有下一輪 @layout sidebar:50 open:callgraph,locals
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide {i} {j} @tts [next] 開始內層迴圈，從左到右檢查相鄰的兩個數字 | @2 [next] 繼續檢查下一對相鄰數字 @layout sidebar:50 open:callgraph,locals
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]} {arr[j + 1]} @tts [next] 比較第 {j} 格的 {arr[j]} 和第 {j} 格後一格的 {arr[j + 1]}，前面比較大嗎 | @2 [next] 再比較一次相鄰兩格 @layout sidebar:50 open:callgraph,locals
                swap(arr[j], arr[j + 1]);  //@ @guide {arr[j]} {arr[j + 1]} @tts [next] 前面比後面大，交換這兩格，讓較大的數字往右移動 @layout sidebar:50 open:callgraph,locals
            }
        }
    }
}  //@ @tts [next] 泡沫排序完成，準備回到主程式 @layout sidebar:50 open:callgraph

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide {arr} @tts [next] 建立三個數字的陣列，初始內容是 {arr}，接著觀察泡沫排序 @layout sidebar:55 open:container close:locals
    bubbleSort(arr);  //@ @guide {arr} @tts [step-in] 呼叫泡沫排序函式，進入函式觀察每一輪的比較與交換 | @2 [next] 排序函式已經結束，回到主程式，陣列內容是 {arr} @layout sidebar:55 open:container,callgraph
    cout << "排序後：";  //@ @guide {arr} @tts [next] 排序完成，現在輸出排序後的結果 @layout sidebar:55 open:container
    for (int x : arr) cout << x << " ";  //@ @guide {arr} {x} @tts [next] 逐一輸出陣列元素，目前輸出 {x} | @2 [next] 繼續輸出下一個元素 @layout sidebar:55 open:container
    cout << endl;  //@ @guide {arr} @tts [next] 換行，排序後的陣列是 {arr} @layout sidebar:55 open:container
    return 0;  //@ @guide {arr} @tts [continue] 主程式回傳零，程式正常結束 @layout sidebar:55 open:container
}