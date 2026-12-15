#include <iostream>
#include <queue>
using namespace std;

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int t, x;
  cin >> t;
  while (t--) {
    // Max-heap, duy trì nửa đầu các phần tử (lưu các giá trị nhỏ)
    priority_queue<int, vector<int>, less<int>> a;
    // Min-heap, duy trì nửa sau các phần tử (lưu các giá trị lớn)
    priority_queue<int, vector<int>, greater<int>> b;
    while (cin >> x, x) {
      // Nếu là thao tác truy vấn và xóa, in ra và xóa phần tử đỉnh của max-heap
      // Vì bài này yêu cầu in ra trung vị nhỏ hơn (khi có số lượng phần tử chẵn
      // sẽ có hai ứng viên trung vị) Điều này hơi khác một chút so với phần
      // giải thích tìm phần tử lớn thứ k ở trên, nhưng nếu đã hiểu phần trên
      // thì chỉ cần biến đổi nhẹ là sẽ rõ
      if (x == -1) {
        cout << a.top() << '\n';
        a.pop();
      }
      // Nếu là thao tác chèn, dựa vào giá trị đỉnh của max-heap để chọn heap
      // phù hợp và chèn vào
      else {
        if (a.empty() || x <= a.top())
          a.push(x);
        else
          b.push(x);
      }
      // Điều chỉnh lại cặp heap đối đỉnh
      if (a.size() > (a.size() + b.size() + 1) / 2) {
        b.push(a.top());
        a.pop();
      } else if (a.size() < (a.size() + b.size() + 1) / 2) {
        a.push(b.top());
        b.pop();
      }
    }
  }
  return 0;
}
