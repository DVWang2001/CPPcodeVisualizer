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
    int n = arr.size();  //@ @guide 取得陣列長度 n={n} @tts [next] 取得陣列長度 n 等於 {n} @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {  //@ @guide 外層迴圈：第 {i} 輪，最大的數字會被推到最右邊 @tts [next] 開始第 {i} 輪，走完這一輪最大的數字會被推到最右邊 | @2 [next] 繼續下一輪 | @3 [next] 最後一輪，陣列已排序完成 @layout sidebar:55 open:container close:locals
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide 內層迴圈：比較相鄰兩格 arr[{j}] 和 arr[{j+1}] @tts [next] 內層迴圈開始，比較相鄰兩格 | @2 [next] 繼續比較下一對 | @3 [next] 這一輪比較結束 @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]:orange} {arr[j+1]:lime} 相鄰兩格：前面 {arr[j]} 比後面 {arr[j+1]} 大，要交換 @tts [next] 發現前面 {arr[j]} 比後面 {arr[j+1]} 大，[anim]要交換它們 @layout pop:arr:orange,lime
                swap(arr[j], arr[j + 1]);  //@ @guide {arr[j]:lime} {arr[j+1]:orange} 交換完成，現在 arr[{j}] 是 {arr[j]}，arr[{j+1}] 是 {arr[j+1]} @tts [next] 交換完成，繼續比較下一對 @layout pop:arr:lime,orange
            }  //@ @guide {arr[j]:orange} {arr[j+1]:lime} 相鄰兩格：前面 {arr[j]} 不大於後面 {arr[j+1]}，不用交換 @tts [next] 前面 {arr[j]} 不大於後面 {arr[j+1]}，不用交換，繼續比較下一對 @layout pop:arr:orange,lime
        }
    }
}  //@ @guide bubbleSort 結束，陣列已排序完成：{arr} @tts [next] bubbleSort 結束，陣列已排序完成 @layout sidebar:55 open:container

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide 初始陣列：{arr} @tts [next] 宣告陣列，初始值為 3、1、2 @layout sidebar:55 open:container close:locals
    bubbleSort(arr);  //@ @guide [呼叫 bubbleSort#blue] 排序前陣列：{arr} @tts [step-in] 呼叫 bubbleSort 進行排序 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";  //@ @guide 排序後陣列：{arr} @tts [next] 排序完成，印出結果 @layout sidebar:55 open:container
    for (int x : arr) cout << x << " ";  //@ @guide 印出元素：{x} @tts [next] 印出元素 {x}
    cout << endl;
    return 0;  //@ @guide 程式結束 @tts [continue] 程式結束
}