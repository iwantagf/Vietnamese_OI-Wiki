author: Ir1d, cqnuljs, akakw1, MingqiHuang, Chrogeek, henrytbtrue, Planet6174, StudyingFather

## Khái niệm tệp

Tệp là tập hợp các dữ liệu liên quan được thu thập cho một mục đích cụ thể. C/C++ coi mỗi tệp là một luồng byte có thứ tự, mỗi tệp đều kết thúc bằng **ký hiệu kết thúc tệp** (EOF). Trước khi thao tác với tệp, chương trình cần mở tệp để liên kết nó với một luồng (tức chuỗi byte), và đóng tệp lại sau khi sử dụng xong.

C/C++ chia tệp thành tệp văn bản và tệp nhị phân. Tệp văn bản chính là tệp chứa văn bản đơn thuần (trọng tâm), còn tệp nhị phân là tệp có định dạng đặc biệt hoặc tệp mã thực thi, v.v.

## Các bước thao tác với tệp

1. Mở tệp, trỏ con trỏ tệp vào tệp và xác định kiểu mở tệp;  
2. Thực hiện các thao tác đọc, ghi trên tệp (những thao tác chủ yếu dùng trong thi đấu, các thao tác khác tạm thời không đề cập);  
3. Đóng tệp sau khi sử dụng xong.

## Hàm `freopen`

### Giới thiệu hàm

Hàm này dùng để chuyển hướng luồng nhập/xuất được chỉ định sang tệp theo cách thức chỉ định, nằm trong tệp tiêu đề `stdio.h (cstdio)`. Hàm này có thể thay đổi môi trường nhập/xuất mà không cần sửa đổi mã nguồn ban đầu, nhưng cần đảm bảo luồng được sử dụng là đáng tin cậy.

Hàm chủ yếu có ba chế độ: đọc, ghi và ghi nối tiếp.

### Cú pháp lệnh

```cpp
FILE* freopen(const char* filename, const char* mode, FILE* stream);
```

### Giải thích tham số

-   `filename`: Tên tệp cần mở
-   `mode`: Chế độ mở tệp, biểu thị quyền truy cập tệp
-   `stream`: Con trỏ tệp, thường dùng luồng tệp chuẩn (`stdin/stdout`) hoặc luồng xuất lỗi chuẩn (`stderr`)
-   Giá trị trả về: Con trỏ tệp trỏ đến tệp vừa mở

### Các định dạng mở tệp (đọc thêm)

-   `r`: Mở tệp ở chế độ chỉ đọc, tệp bắt buộc phải tồn tại, chỉ cho phép đọc dữ liệu **(thường dùng)**
-   `r+`: Mở tệp ở chế độ đọc/ghi, tệp bắt buộc phải tồn tại, cho phép đọc/ghi dữ liệu
-   `rb`: Mở tệp nhị phân ở chế độ chỉ đọc, tệp bắt buộc phải tồn tại, chỉ cho phép đọc dữ liệu
-   `rb+`: Mở tệp nhị phân ở chế độ đọc/ghi, tệp bắt buộc phải tồn tại, cho phép đọc/ghi dữ liệu
-   `rt+`: Mở tệp văn bản ở chế độ đọc/ghi, cho phép đọc/ghi dữ liệu
-   `w`: Mở tệp ở chế độ chỉ ghi, nếu tệp chưa tồn tại sẽ tạo mới, ngược lại sẽ xóa sạch nội dung, chỉ cho phép ghi dữ liệu **(thường dùng)**
-   `w+`: Mở tệp ở chế độ đọc/ghi, nếu tệp chưa tồn tại sẽ tạo mới, ngược lại sẽ xóa sạch nội dung, cho phép đọc/ghi dữ liệu
-   `wb`: Mở tệp nhị phân ở chế độ chỉ ghi, nếu tệp chưa tồn tại sẽ tạo mới, ngược lại sẽ xóa sạch nội dung, chỉ cho phép ghi dữ liệu
-   `wb+`: Mở tệp nhị phân ở chế độ đọc/ghi, nếu tệp chưa tồn tại sẽ tạo mới, ngược lại sẽ xóa sạch nội dung, cho phép đọc/ghi dữ liệu
-   `a`: Mở tệp ở chế độ chỉ ghi, nếu tệp chưa tồn tại sẽ tạo mới, khi ghi sẽ nối thêm dữ liệu vào cuối tệp (giữ lại ký tự EOF)
-   `a+`: Mở tệp ở chế độ đọc/ghi, nếu tệp chưa tồn tại sẽ tạo mới, khi ghi sẽ nối thêm dữ liệu vào cuối tệp (không giữ lại ký tự EOF)
-   `at+`: Mở tệp văn bản ở chế độ đọc/ghi, khi ghi sẽ nối thêm dữ liệu vào cuối tệp
-   `ab+`: Mở tệp nhị phân ở chế độ đọc/ghi, khi ghi sẽ nối thêm dữ liệu vào cuối tệp

### Cách sử dụng

Đọc nội dung tệp:

```cpp
freopen("data.in", "r", stdin);
// data.in là tên tệp cần đọc, phải đặt cùng thư mục với tệp thực thi
```

Xuất ra tệp:

```cpp
freopen("data.out", "w", stdout);
// data.out là tên tệp xuất ra, nằm cùng thư mục với tệp thực thi
```

Đóng luồng nhập/xuất chuẩn

```cpp
fclose(stdin);
fclose(stdout);
```

??? note "Chú ý"
    Các hàm như `printf/scanf/cin/cout` mặc định sử dụng `stdin/stdout`; sau khi chuyển hướng `stdin/stdout`, các hàm này sẽ nhập/xuất trực tiếp vào tệp đã được chuyển hướng.

### Mẫu mã nguồn

```cpp
#include <cstdio>
#include <iostream>

int main(void) {
  freopen("data.in", "r", stdin);
  freopen("data.out", "w", stdout);
  /*
  Đoạn mã ở giữa không cần thay đổi, cứ sử dụng trực tiếp cin và cout là được
  */
  fclose(stdin);
  fclose(stdout);
  return 0;
}
```

## Hàm `fopen` (đọc thêm)

Hàm này về cơ bản giống với `freopen`, hàm sẽ mở tệp được chỉ định và trả về con trỏ tới tệp vừa mở.

### Nguyên mẫu hàm

```cpp
FILE* fopen(const char* path, const char* mode)
```

Ý nghĩa các tham số tương tự như `freopen`.

### Các hàm đọc/ghi khả dụng (cơ bản)

-   `fread/fwrite`
-   `fgetc/fputc`
-   `fscanf/fprintf`
-   `fgets/fputs`

### Cách sử dụng

```cpp
FILE *in, *out;  // Khai báo con trỏ tệp
in = fopen("data.in", "r");
out = fopen("data.out", "w");
/*
do what you want to do
*/
fclose(in);
fclose(out);
```

## Luồng nhập/xuất tệp `ifstream/ofstream` của C++

### Cách sử dụng

Đọc nội dung tệp:

```cpp
ifstream fin("data.in");
// data.in là đường dẫn tương đối hoặc tuyệt đối của tệp cần đọc
```

Xuất ra tệp:

```cpp
ofstream fout("data.out");
// data.out là đường dẫn tương đối hoặc tuyệt đối của tệp cần xuất
```

Đóng luồng nhập/xuất tệp

```cpp
fin.close();
fout.close();
```

### Mẫu mã nguồn

```cpp
#include <fstream>
using namespace std;  // Cả hai kiểu đều nằm trong không gian tên std

ifstream fin("data.in");
ofstream fout("data.out");

int main(void) {
  /*
  Đoạn mã ở giữa chỉ cần đổi cin thành fin, cout thành fout là được
  */
  fin.close();
  fout.close();
  return 0;
}
```

## Tài liệu tham khảo

1.  Thông tin học Áo Tái Nhất Bản Thông (信息学奥赛一本通)
