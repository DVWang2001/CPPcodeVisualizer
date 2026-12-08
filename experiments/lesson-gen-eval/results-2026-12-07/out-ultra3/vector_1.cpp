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
    int n = arr.size();  //@ @guide 陣列長度 n={n} @tts [next] 取得陣列長度 n={n} @layout sidebar:40 open:callgraph
    for (int i = 0; i < n; i++) {  //@ @guide 外層迴圈：第 {i} 輪，把最大的推到第 {n-i-1} 位 @tts [next] 開始第 {i} 輪，目標把最大的推到第 {n-i-1} 位 | @2 [next] 第 {i} 輪結束，看還有沒有下一輪 @layout sidebar:55 open:container close:locals
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide 內層迴圈：從左走到右，比較相鄰兩格 @tts [next] 內層迴圈開始，從左走到右比較相鄰兩格 | @2 [next] 這一輪比完了，看還有沒有下一輪
            if (arr[j] > arr[j + 1]) {  //@ @guide 比較 arr[{j}]={arr[j]} 與 arr[{j+1}]={arr[j+1]} @tts [next] 比較 arr[{j}]={arr[j]} 與 arr[{j+1}]={arr[j+1]} | @2 [next] 比較 arr[{j}]={arr[j]} 與 arr[{j+1}]={arr[j+1]} @layout pop:arr:orange,lime
                swap(arr[j], arr[j + 1]);  //@ @guide 交換 arr[{j}] 與 arr[{j+1}]，目前陣列：{arr} @tts [next] 前面比較大，交換 arr[{j}] 和 arr[{j+1}] @layout pull:arr:orange,lime->lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide 初始陣列：{arr} @tts [next] 宣告陣列，初始值為 3、1、2 @layout sidebar:55 open:container close:locals
    bubbleSort(arr);  //@ @guide [排序開始#blue] 呼叫 bubbleSort @tts [step-in] 從 main 出發，呼叫 bubbleSort 排序 | @2 [next] 遞迴全部結束，回到 main @layout sidebar:50 open:callgraph,container
    cout << "排序後：";  //@ @tts [next] 印出排序後的陣列
    for (int x : arr) cout << x << " ";  //@ @guide 最終結果：{arr} @tts [next] 依序印出每個元素
    cout << endl;  //@ @tts [continue] 程式結束
    return 0;
}