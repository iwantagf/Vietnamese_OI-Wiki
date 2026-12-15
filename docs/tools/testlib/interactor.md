Interactor, tức trình tương tác, được dùng để tương tác với chương trình của thí sinh trong bài toán tương tác. Để tìm hiểu về bài toán tương tác, xem [Giới thiệu dạng bài - Bài toán tương tác](../../contest/problems.md#bài-toán-tương-tác).

???+ note "Note"
    Testlib chỉ hỗ trợ bài toán tương tác theo dạng Codeforces, tức hai chương trình tương tác với nhau. Không hỗ trợ dạng NOI nơi thí sinh viết hàm để tương tác với các hàm khác.

Vui lòng đọc [Tổng quan](./general.md) trước khi đọc nội dung bên dưới.

Testlib cung cấp cho interactor một luồng đặc biệt `std::fstream tout`, đây là một luồng log; bạn có thể ghi vào nó trong interactor và đọc bằng `ouf` trong checker.

Trong interactor, chúng ta đọc dữ liệu test của bài toán từ `inf`, ghi đầu vào chuẩn cho chương trình thí sinh (và lời giải mẫu) vào `stdout` (trực tuyến), đọc đầu ra của thí sinh từ `ouf` (trực tuyến), và đọc đầu ra chuẩn từ `ans` (trực tuyến).

Nếu interactor trả về trạng thái ok, checker (nếu có) sẽ tiếp quản công việc để kiểm tra tính hợp lệ của đáp án.

## Cách sử dụng

Windows:

```bat
interactor.exe <Input_File> <Output_File> [<Answer_File> [<Result_File> [-appes]]],
```

Linux:

```bash
./interactor.out <Input_File> <Output_File> [<Answer_File> [<Result_File> [-appes]]],
```

## Ví dụ đơn giản

???+ note "Đề bài"
    interactor chọn ngẫu nhiên một số nguyên trong phạm vi $[1,10^9]$, bạn cần viết một chương trình để đoán số đó, bạn có thể hỏi tối đa $50$ lần một số nguyên trong phạm vi $[1,10^9]$.
    
    interactor sẽ trả về:
    
    `1`: số được hỏi giống với đáp án, chương trình của bạn nên dừng hỏi.
    
    `0`: số được hỏi nhỏ hơn đáp án.
    
    `2`: số được hỏi lớn hơn đáp án.

Lưu ý trong bài này chúng ta không cần `ans`, vì không cần so sánh với đầu ra chuẩn; tuy nhiên trong các bài khác có thể cần làm như vậy.

```cpp
int main(int argc, char** argv) {
  registerInteraction(argc, argv);
  int n = inf.readInt();  // Chọn số
  cout.flush();           // Xả bộ đệm
  int left = 50;
  bool found = false;
  while (left > 0 && !found) {
    left--;
    int a = ouf.readInt(1, 1000000000);  // Hỏi
    if (a < n)
      cout << 0 << endl;
    else if (a > n)
      cout << 2 << endl;
    else
      cout << 1 << endl, found = true;
    cout.flush();
  }
  if (!found) quitf(_wa, "couldn't guess the number with 50 questions");
  ouf.readEof();
  quitf(_ok, "guessed the number with %d questions!", 50 - left);
}
```

**Bài viết này chủ yếu được dịch từ [Interactors with testlib.h - Codeforces](https://codeforces.com/blog/entry/18455). Kho lưu trữ GitHub của `testlib.h` là [MikeMirzayanov/testlib](https://github.com/MikeMirzayanov/testlib).**
