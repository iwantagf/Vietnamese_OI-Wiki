author: CBW2007, ChungZH, Marcythm, abc1763613206, Ir1d

## Lời nói đầu

DFS (Tìm kiếm theo chiều sâu) là một thuật toán phổ biến; phần lớn các bài toán đều có thể giải bằng DFS, nhưng trong đa số trường hợp, đây chỉ là thuật toán để ăn điểm thành phần, rất ít bài toán có lời giải chuẩn là tìm kiếm vét cạn thuần túy, bởi vì độ phức tạp thời gian của DFS rất cao. (Nếu bạn chưa học DFS thì hãy tự bổ sung kiến thức này trước nhé.)

Đã không thể trở thành lời giải chuẩn thì hãy cố gắng ăn thêm nhiều điểm thành phần nhất có thể. Bài viết này sẽ giới thiệu một số kỹ thuật tối ưu thực dụng (thường gọi là "cắt tỉa").

Trước tiên hãy xem một đoạn mẫu tìm kiếm theo chiều sâu, các mẫu sau này sẽ được chỉnh sửa dựa trên nền tảng này.

```cpp
int ans = trường hợp tệ nhất, now;  // now là đáp án hiện tại

void dfs(giá trị truyền vào) {
  if (đã đến đích)
    ans = chọn kết quả tốt nhất giữa lời giải hiện tại và lời giải đã có;
  for (duyệt qua mọi khả năng)
    if (khả thi) {
      thực hiện thao tác;
      dfs(thu nhỏ quy mô);
      hoàn tác thao tác;
    }
}
```

Trong đó `ans` có thể là bản ghi của lời giải, khi đó việc chọn kết quả tốt nhất giữa lời giải hiện tại và lời giải đã có sẽ trở thành xuất ra lời giải.

## Các phương pháp cắt tỉa

Có ba phương pháp cắt tỉa thường dùng nhất: tìm kiếm có nhớ, cắt tỉa theo tính tối ưu, và cắt tỉa theo tính khả thi.

### Tìm kiếm có nhớ

Vì trong quá trình tìm kiếm, các giá trị truyền vào giống nhau thường mang lại lời giải giống nhau, nên ta có thể dùng mảng để lưu nhớ lại; xem chi tiết tại [Tìm kiếm có nhớ](../dp/memo.md).

**Mẫu:**

```cpp
int g[MAXN];  // Khai báo mảng lưu nhớ
int ans = trường hợp tệ nhất, now;

void dfs(giá trị truyền vào) {
  if (g[quy mô] != giá trị không hợp lệ)
    return;  // Hoặc ghi nhận lời giải, tùy trường hợp
  if (đã đến đích)
    ans = chọn kết quả tốt nhất giữa lời giải hiện tại và lời giải đã
        có;  // Xuất lời giải, tùy trường hợp
  for (duyệt qua mọi khả năng)
    if (khả thi) {
      thực hiện thao tác;
      dfs(thu nhỏ quy mô);
      hoàn tác thao tác;
    }
}

int main() {
  // ...
  memset(g, giá trị không hợp lệ, sizeof(g));  // Khởi tạo mảng lưu nhớ
  // ...
}
```

### Cắt tỉa theo tính tối ưu

Một nguyên nhân khác khiến việc tìm kiếm chạy chậm là vẫn tiếp tục tìm kiếm ngay cả khi lời giải hiện tại đã tệ hơn lời giải đã có; khi đó ta chỉ cần kiểm tra xem lời giải hiện tại đã tệ hơn lời giải đã có hay chưa.

**Mẫu:**

```cpp
int ans = trường hợp tệ nhất, now;

void dfs(giá trị truyền vào) {
  if (now tệ hơn đáp án của ans) return;
  if (đã đến đích)
    ans = chọn kết quả tốt nhất giữa lời giải hiện tại và lời giải đã có;
  for (duyệt qua mọi khả năng)
    if (khả thi) {
      thực hiện thao tác;
      dfs(thu nhỏ quy mô);
      hoàn tác thao tác;
    }
}
```

### Cắt tỉa theo tính khả thi

Trong quá trình tìm kiếm, việc tiếp tục tìm kiếm khi lời giải hiện tại đã không còn dùng được nữa cũng là nguyên nhân làm chương trình chạy chậm.

**Mẫu:**

```cpp
int ans = trường hợp tệ nhất, now;

void dfs(giá trị truyền vào) {
  if (lời giải hiện tại đã không còn khả thi) return;
  if (đã đến đích)
    ans = chọn kết quả tốt nhất giữa lời giải hiện tại và lời giải đã có;
  for (duyệt qua mọi khả năng)
    if (khả thi) {
      thực hiện thao tác;
      dfs(thu nhỏ quy mô);
      hoàn tác thao tác;
    }
}
```

## Tư duy cắt tỉa

Có rất nhiều hướng tư duy cắt tỉa, phần lớn cần phân tích cụ thể tùy từng bài toán; dưới đây xin giới thiệu ngắn gọn một vài hướng tư duy cắt tỉa phổ biến.

-   Phương pháp xét cực hạn: Xét trường hợp cực hạn, nếu ngay cả trường hợp cực hạn (lý tưởng nhất) cũng không thể thỏa mãn, thì kết quả tìm kiếm trong thực tế chắc chắn không thể tối ưu hơn được.

-   Phương pháp điều chỉnh: Thông qua việc so sánh các cây con để cắt bỏ những cây con trùng lặp và những cây con rõ ràng không có "triển vọng" tốt nhất.

-   Phương pháp toán học: Ví dụ trong lý thuyết đồ thị dựa vào thành phần liên thông, trong số học dựa vào phân tích phương trình đồng dư, dựa vào đánh giá bất đẳng thức để ước lượng cận dưới, v.v.

## Bài tập ví dụ

???+ note "Bài toán phân công công việc"
    Có $n$ ($1 \leq n \leq 15$) công việc cần phân công cho $n$ người hoàn thành, mỗi người làm một việc. Thời gian người thứ $i$ hoàn thành công việc thứ $k$ là một số nguyên dương $t_{i,k}$ ($1 \leq t_{i,k} \leq 10^4$), với $1 \leq i, k \leq n$. Hãy xác định một phương án phân công sao cho tổng thời gian hoàn thành $n$ công việc này là nhỏ nhất.

Vì mỗi người đều phải được phân công một công việc, ở đây có thể tạo một mảng hai chiều `time[i][j]` dùng để biểu diễn thời gian người thứ $i$ hoàn thành công việc số $j$. Dùng một vòng lặp để phân công công việc bắt đầu từ người thứ 1 cho đến khi tất cả mọi người đều được phân công. Khi phân công công việc cho người thứ $i$, lại duyệt kiểm tra từng công việc xem đã được phân công hay chưa; nếu chưa thì phân công cho người thứ $i$, ngược lại thì kiểm tra công việc tiếp theo. Có thể dùng một mảng một chiều `is_working[j]` để biểu diễn việc công việc số $j$ đã được phân công hay chưa: chưa phân công thì `is_working[j]=0`, ngược lại là `is_working[j]=1`. Vận dụng tư tưởng quay lui, sau khi vòng lặp của một người kết thúc, quay lại người trước đó, hủy bỏ công việc vừa phân công lần này, rồi thử phân công công việc tiếp theo cho đến khi phân công được. Như vậy, sau khi quay lui về tới người thứ 1, ta sẽ thu được tất cả các lời giải khả thi.

Kiểm tra phân công công việc thực chất là kiểm tra sao cho khi thu được lời giải khả thi, các chỉ số chiều thứ nhất của mảng hai chiều đôi một khác nhau và các chỉ số chiều thứ hai cũng đôi một khác nhau. Mà ta cần tìm tổng thời gian nhỏ nhất để hoàn thành $n$ công việc này, tức là phương án có tổng thời gian nhỏ nhất trong các lời giải khả thi, nên cần khai báo thêm một biến toàn cục `cost_time_total_min` biểu diễn tổng thời gian nhỏ nhất trong các lời giải đã tìm thấy đến hiện tại; ban đầu `cost_time_total_min` được gán bằng tổng các `time[i][i]`, tức tổng thời gian làm việc trên đường chéo chính. Khi tất cả mọi người đều đã được phân công công việc, so sánh giá trị giữa `count` và `cost_time_total_min`: nếu `count` nhỏ hơn `cost_time_total_min`, chứng tỏ đã tìm được một lời giải tốt hơn, lúc này gán `count` cho `cost_time_total_min`.

Tuy nhiên, xét về hiệu năng thuật toán, ở đây vẫn còn một bước tối ưu cắt tỉa có thể thực hiện. Đó là mỗi lần tính giá trị biến chi phí cục bộ `count`, nếu nhận thấy `count` đã lớn hơn `cost_time_total_min`, thì không cần thiết phải phân công tiếp xuống dưới nữa, vì lời giải thu được lúc này chắc chắn không phải là lời giải tối ưu.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/search/code/opt/opt_1.cpp"
    ```
