author: Ir1d, HeRaNO, NachtgeistW, i-Yirannn, bear-good, ranwen, CoelacanthusHex, billchenchina, Tiger3018, Xeonacid

## Lemon

???+ warning "Warning"
    Trên macOS, Lemon có thể đo bộ nhớ không chính xác do macOS thiếu một số công cụ giám sát của Linux và Lemon-Linux cũng chưa được tối ưu hóa cho macOS.

**Lemon** là công cụ chấm bài mã nguồn mở do zhipeng-jia phát triển, mã nguồn được lưu trữ tại [zhipeng-jia/project-lemon](https://github.com/zhipeng-jia/project-lemon).

### Các phiên bản có thể chạy trực tiếp

-   Ir1d cung cấp một phiên bản đã biên dịch sẵn trên Linux, mã nguồn được lưu trữ tại [FreestyleOJ/Project\_lemon](https://github.com/FreestyleOJ/Project_lemon/tree/Built).
-   (Đã ngừng bảo trì) Menci cung cấp một phiên bản cập nhật hơn, mã nguồn được lưu trữ tại [Menci/Lemon](https://github.com/Menci/Lemon/).
-   (Đã ngừng bảo trì) Dust1404 duy trì một phiên bản hỗ trợ các tính năng như thư mục con và chấm từng bài riêng lẻ, mã nguồn được lưu trữ tại [Dust1404/Project\_LemonPlus](https://github.com/Dust1404/Project_LemonPlus).
-   iotang và Coelacanthus duy trì một phiên bản hỗ trợ các tính năng như thư mục con và chấm từng bài riêng lẻ, mã nguồn được lưu trữ tại [Project-LemonLime/Project\_LemonLime](https://github.com/Project-LemonLime/Project_LemonLime).

### Tự biên dịch

Ubuntu:

```bash
sudo apt update
sudo apt install qt5-default build-essential git -y
git clone --depth=1 https://github.com/Menci/Lemon.git
cd lemon
# Có thể thay đổi số sau -j để điều chỉnh số luồng của make job
./make -j2
sudo install -Dm755 -t /usr/bin/ Lemon
```

Để biên dịch LemonLime, vui lòng tham khảo [Hướng dẫn biên dịch](https://github.com/Project-LemonLime/Project_LemonLime/blob/master/BUILD.md) của LemonLime.

### Định dạng dữ liệu

Trước tiên, mở lemon và chọn "Tạo bài thi mới", sau đó mở thư mục chứa bài thi mới tạo.

Đề bài và dữ liệu test cần tuân theo định dạng sau:

```text
├── data
│   ├── gendata.py
│   ├── product
│   │   ├── product100.in
│   │   ├── product100.out
│   │   ├── product10.in
│   │   ├── product10.out
│   │   ├── product11.in
...
```

Sau khi đã thêm xong toàn bộ các bài thi, quay lại lemon và chọn "Tự động thêm bài thi". Lúc này, các bài thi và bộ test sẽ hiển thị trong lemon.
