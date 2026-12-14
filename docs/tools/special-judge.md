author: Xeonacid, NachtgeistW, 2014CAIS01, sshwy, Chrogeek, Menci, yzy-1

Trang này chủ yếu giới thiệu cách viết spj cho một số công cụ chấm bài / OJ.

## Giới thiệu

**Special Judge** (viết tắt: spj, tên gọi khác: checker) là chương trình dùng để kiểm tra tính hợp lệ của đáp án khi một bài toán có nhiều lời giải đúng.

???+ warning "Warning"
    spj cũng cần kiểm tra xem cuối tệp có nội dung dư thừa hay không, cũng như định dạng đầu ra có chính xác không (chẳng hạn đề bài yêu cầu các số cách nhau bởi một dấu cách, nhưng thí sinh lại xuống dòng). Tuy nhiên, hiện tại chỉ có Testlib là làm được điều đầu tiên một cách thuận tiện, còn điều thứ hai hầu như không ai chủ động kiểm tra.
    
    Khi kiểm tra số thực cần chú ý đến NaN. Cách kiểm tra không hợp lý có thể dẫn đến trường hợp chỉ cần xuất ra NaN là được AC.
    
    Khi đọc tệp của thí sinh cần kiểm tra xem đã đọc đúng nội dung cần thiết hay chưa, tránh gây ra lỗi thực thi (Runtime Error) cho spj. (Một số OJ sẽ coi lỗi thực thi của spj là lỗi hệ thống - System Error)

???+ note "Note"
    Dưới đây đều lấy C++ làm ngôn ngữ lập trình, với ví dụ: «yêu cầu hiệu giữa đáp án chuẩn và đáp án của thí sinh nhỏ hơn 1e-3, tên tệp là num, điểm tối đa cho mỗi test là 10 điểm».

## Testlib

Xem thêm: [Testlib/Giới thiệu](./testlib/index.md), [Testlib/Checker](./testlib/checker.md)

Testlib là một thư viện C++, dùng để hỗ trợ người ra đề viết các bài toán lập trình thi đấu bằng C++.

Các công cụ chấm bài / OJ bắt buộc sử dụng Testlib làm spj: Codeforces, Luogu, UOJ, v.v.

Các công cụ chấm bài / OJ có thể sử dụng Testlib làm spj: LibreOJ ([Lyrio](https://github.com/lyrio-dev)), Lemon, Nowcoder, v.v.

Phiên bản Testlib đã chỉnh sửa dành cho SYZOJ 2 được lưu trữ tại [pastebin](https://pastebin.com/3GANXMG7)[^1], tuy nhiên phiên bản chỉnh sửa này chưa sửa đổi chế độ tương tác. Tại [syzoj/testlib](https://github.com/syzoj/testlib) có lưu trữ một bản Testlib có thể sử dụng chế độ tương tác trên SYZOJ 2.

Phiên bản Testlib đã chỉnh sửa dành cho Lemon được lưu trữ tại [GitHub - GitPinkRabbit/Testlib-for-Lemons](https://github.com/GitPinkRabbit/Testlib-for-Lemons). Lưu ý phiên bản Testlib này khi đăng ký checker phải dùng `registerLemonChecker()`, chứ không phải `registerTestlibCmd()`. Phiên bản này kế thừa từ [bản cũ của matthew99](https://paste.ubuntu.com/p/JsTspHHnmB/), bổ sung thêm một số tính năng mới của Testlib. Nếu bạn sử dụng LemonLime, bạn có thể dùng Testlib nguyên bản.

Phiên bản Testlib đã chỉnh sửa dành cho DOMJudge được lưu trữ tại [cn-xcpc-tools/testlib-for-domjudge](https://github.com/cn-xcpc-tools/testlib-for-domjudge). Phiên bản Testlib này đồng thời có thể dùng làm checker cho Special Judge và interactor cho bài tương tác.

Phiên bản Testlib đã chỉnh sửa dành cho Arbiter được lưu trữ tại [testlib-for-arbiter](https://github.com/HeRaNO/ChickenRibs/tree/master/testlib-for-arbiter).

Phần lớn các công cụ chấm bài / OJ khác cần chỉnh sửa Testlib theo định dạng viết spj của chúng, rồi tải lên `testlib.h` cùng với spj; hoặc đặt `testlib.h` vào thư mục include.

```cpp
#include "testlib.h"
//
#include <cmath>

int main(int argc, char *argv[]) {
  /*
   * inf: đầu vào
   * ouf: đầu ra của thí sinh
   * ans: đầu ra chuẩn
   */
  registerTestlibCmd(argc, argv);

  double pans = ouf.readDouble(), jans = ans.readDouble();

  if (abs(pans - jans) < 1e-3)
    quitf(_ok, "Good job\n");
  else
    quitf(_wa, "Too big or too small, expected %f, found %f\n", jans, pans);
}
```

## Lemon

???+ note "Note"
    Lemon đã có sẵn phiên bản chỉnh sửa của [Testlib](#testlib), khuyến nghị sử dụng Testlib.
    
    Phiên bản mới nhất của LemonLime đã hỗ trợ viết trình chấm bằng Testlib nguyên bản; nếu bạn sử dụng LemonLime, khuyến nghị sử dụng Testlib.

```cpp
#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
  /*
   * argv[1]: đầu vào
   * argv[2]: đầu ra của thí sinh
   * argv[3]: đầu ra chuẩn
   * argv[4]: điểm tối đa của một test
   * argv[5]: xuất điểm cuối cùng (0 ~ argv[4])
   * argv[6]: xuất báo cáo lỗi
   */
  FILE* fin = fopen(argv[1], "r");
  FILE* fout = fopen(argv[2], "r");
  FILE* fstd = fopen(argv[3], "r");
  FILE* fscore = fopen(argv[5], "w");
  FILE* freport = fopen(argv[6], "w");

  double pans, jans;
  fscanf(fout, "%lf", &pans);
  fscanf(fstd, "%lf", &jans);

  if (abs(pans - jans) < 1e-3) {
    fprintf(fscore, "%s", argv[4]);
    fprintf(freport, "Good job\n");
  } else {
    fprintf(fscore, "%d", 0);
    fprintf(freport, "Too big or too small, expected %f, found %f\n", jans,
            pans);
  }
}
```

## Cena

```cpp
#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
  /*
   * FILENAME.in: đầu vào
   * FILENAME.out: đầu ra của thí sinh
   * argv[1]: điểm tối đa của một test
   * argv[2]: đầu ra chuẩn
   * score.log: xuất điểm cuối cùng (0 ~ argv[1])
   * report.log: xuất báo cáo lỗi
   */
  FILE* fin = fopen("num.in", "r");
  FILE* fout = fopen("num.out", "r");
  FILE* fstd = fopen(argv[2], "r");
  FILE* fscore = fopen("score.log", "w");
  FILE* freport = fopen("report.log", "w");

  double pans, jans;
  fscanf(fout, "%lf", &pans);
  fscanf(fstd, "%lf", &jans);

  if (abs(pans - jans) < 1e-3) {
    fprintf(fscore, "%s", argv[1]);
    fprintf(freport, "Good job\n");
  } else {
    fprintf(fscore, "%d", 0);
    fprintf(freport, "Too big or too small, expected %f, found %f\n", jans,
            pans);
  }
}
```

## CCR

```cpp
#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
  /*
   * stdin: đầu vào
   * argv[2]: đầu ra chuẩn
   * argv[3]: đầu ra của thí sinh
   * stdout:L1: xuất tỉ lệ điểm cuối cùng (0 ~ 1)
   * stdout:L2: xuất báo cáo lỗi
   */
  FILE* fout = fopen(argv[3], "r");
  FILE* fstd = fopen(argv[2], "r");

  double pans, jans;
  fscanf(fout, "%lf", &pans);
  fscanf(fstd, "%lf", &jans);

  if (abs(pans - jans) < 1e-3) {
    printf("%d\n", 1);
    printf("Good job\n");
  } else {
    printf("%d\n", 0);
    printf("Too big or too small, expected %f, found %f\n", jans, pans);
  }
}
```

## Arbiter

```cpp
#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
  /*
   * argv[1]: đầu vào
   * argv[2]: đầu ra của thí sinh
   * argv[3]: đầu ra chuẩn
   * /tmp/_eval.score:L1: xuất báo cáo lỗi
   * /tmp/_eval.score:L2: xuất điểm cuối cùng
   */
  FILE* fout = fopen(argv[2], "r");
  FILE* fstd = fopen(argv[3], "r");
  FILE* fscore = fopen("/tmp/_eval.score", "w");

  double pans, jans;
  fscanf(fout, "%lf", &pans);
  fscanf(fstd, "%lf", &jans);

  if (abs(pans - jans) < 1e-3) {
    fprintf(fscore, "Good job\n");
    fprintf(fscore, "%d", 10);
  } else {
    fprintf(fscore, "Too big or too small, expected %f, found %f\n", jans,
            pans);
    fprintf(fscore, "%d", 0);
  }
}
```

## HUSTOJ

```cpp
#include <cmath>
#include <cstdio>

#define AC 0
#define WA 1

int main(int argc, char* argv[]) {
  /*
   * argv[1]: đầu vào
   * argv[2]: đầu ra chuẩn
   * argv[3]: đầu ra của thí sinh
   * exit code: trả về kết quả chấm
   */
  FILE* fin = fopen(argv[1], "r");
  FILE* fout = fopen(argv[3], "r");
  FILE* fstd = fopen(argv[2], "r");

  double pans, jans;
  fscanf(fout, "%lf", &pans);
  fscanf(fstd, "%lf", &jans);

  if (abs(pans - jans) < 1e-3)
    return AC;
  else
    return WA;
}
```

## QDUOJ

So sánh ra thì QDUOJ có phần rắc rối hơn. Các bài có spj của nó không có đầu ra chuẩn, chỉ có thể viết trực tiếp `std` vào trong spj, đợi chạy ra đầu ra chuẩn rồi mới kiểm tra.

```cpp
#include <cmath>
#include <cstdio>

#define AC 0
#define WA 1
#define ERROR -1

double solve(...) {
  // std
}

int main(int argc, char* argv[]) {
  /*
   * argv[1]: đầu vào
   * argv[2]: đầu ra của thí sinh
   * exit code: trả về kết quả chấm
   */
  FILE* fin = fopen(argv[1], "r");
  FILE* fout = fopen(argv[2], "r");

  double pans, jans;
  fscanf(fout, "%lf", &pans);

  jans = solve(...);
  if (abs(pans - jans) < 1e-3)
    return AC;
  else
    return WA;
}
```

## HDOJ

Tình huống của HDOJ về cơ bản giống với QDUOJ, cũng cần cài đặt `std` trong spj rồi so sánh với đầu ra của thí sinh. Tuy nhiên, khác với QDUOJ, HDOJ sẽ so sánh đáp án với nội dung mà spj xuất ra luồng đầu ra chuẩn (stdout) rồi mới đưa ra kết quả cuối cùng. Do đó, khi tải lên tệp đáp án chỉ cần tải lên đầu ra của spj khi đúng là được.

HDOJ yêu cầu tải lên tệp nhị phân đã biên dịch trên Windows, chứ không phải mã nguồn.

```cpp
#include <cmath>
#include <cstdio>

double solve(FILE* fin) {
  // std, read input from fin
}

int main(int argc, char* argv[]) {
  /*
   * argv[1]: đầu vào
   * stdin: đầu ra của thí sinh
   */
  FILE* fin = fopen(argv[1], "r");

  double pans, jans;
  if (scanf("%lf", &pans) != 1) {
    printf("WA\n");
    goto finish;
  }

  jans = solve(fin);
  if (abs(pans - jans) < 1e-3)
    printf("AC\n");
  else
    printf("WA\n");

finish:
  fclose(fin);
  return 0;
}
```

Tệp đáp án tương ứng là:

```text
AC
```

## SYZOJ 2

???+ note "Note"
    SYZOJ 2 đã có sẵn phiên bản chỉnh sửa của [Testlib](#testlib), khuyến nghị sử dụng Testlib.
    
    Phiên bản mới nhất của LibreOJ không còn dựa trên SYZOJ nữa, mà dựa trên [Lyrio](https://github.com/lyrio-dev/lyrio). Lyrio hỗ trợ viết trình chấm bằng Testlib nguyên bản, đây cũng là cách làm phổ biến hơn và được khuyến nghị.

```cpp
#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
  /*
   * in: đầu vào
   * user_out: đầu ra của thí sinh
   * answer: đầu ra chuẩn
   * code: mã nguồn của thí sinh
   * stdout: xuất điểm cuối cùng (0 ~ 100)
   * stderr: xuất báo cáo lỗi
   */
  FILE* fin = fopen("input", "r");
  FILE* fout = fopen("user_out", "r");
  FILE* fstd = fopen("answer", "r");
  FILE* fcode = fopen("code", "r");

  double pans, jans;
  fscanf(fout, "%lf", &pans);
  fscanf(fstd, "%lf", &jans);

  if (abs(pans - jans) < 1e-3) {
    printf("%d", 100);
    fprintf(stderr, "Good job\n");
  } else {
    printf("%d", 0);
    fprintf(stderr, "Too big or too small, expected %f, found %f\n", jans,
            pans);
  }
}
```

## Nowcoder

???+ note "Note"
    Nowcoder đã có sẵn phiên bản chỉnh sửa của [Testlib](#testlib), khuyến nghị sử dụng Testlib.

Xem thêm: [Cách ra bài lập trình Special Judge trên Nowcoder](https://www.nowcoder.com/discuss/84666)

```cpp
#include <cmath>
#include <cstdio>

#define AC 0
#define WA 1

int main(int argc, char* argv[]) {
  /*
   * input: đầu vào
   * user_output: đầu ra của thí sinh
   * output: đầu ra chuẩn
   * exit code: trả về kết quả chấm
   */
  FILE* fin = fopen("input", "r");
  FILE* fout = fopen("user_output", "r");
  FILE* fstd = fopen("output", "r");

  double pans, jans;
  fscanf(fout, "%lf", &pans);
  fscanf(fstd, "%lf", &jans);

  if (abs(pans - jans) < 1e-3)
    return AC;
  else
    return WA;
}
```

## DOMJudge

???+ note "Note"
    DOMJudge hỗ trợ spj viết bằng bất kỳ ngôn ngữ nào, xem thêm: [Định dạng output validator của problemarchive.org](https://www.problemarchive.org/wiki/index.php/Output_validator).
    
    DOMJudge đã có sẵn phiên bản chỉnh sửa của [Testlib](#testlib), khuyến nghị sử dụng Testlib.

Tài liệu về Testlib dùng cho DOMJudge và cách nhập gói bài tập Polygon: <https://github.com/cn-xcpc-tools/testlib-for-domjudge>

[Trình so sánh mặc định](https://github.com/Kattis/problemtools/blob/master/support/default_validator/) của DOMJudge đã tích hợp sẵn so sánh số thực với sai số, chỉ cần thêm `float_tolerance 1e-3` vào `validator_flags` trong cấu hình bài toán là được.

```cpp
#include <cmath>
#include <cstdio>

#define AC 42
#define WA 43
char reportfile[50];

int main(int argc, char* argv[]) {
  /*
   * argv[1]: đầu vào
   * argv[2]: đầu ra chuẩn
   * argv[3]: thư mục xuất thông tin chấm bài
   * stdin: đầu ra của thí sinh
   */
  FILE* fin = fopen(argv[1], "r");
  FILE* fstd = fopen(argv[2], "r");
  sprintf(reportfile, "%s/judgemessage.txt", argv[3]);
  FILE* freport = fopen(reportfile, "w");

  double pans, jans;
  scanf("%lf", &pans);
  fscanf(fstd, "%lf", &jans);

  if (abs(pans - jans) < 1e-3) {
    fprintf(freport, "Good job\n");
    return AC;
  } else {
    fprintf(freport, "Too big or too small, expected %f, found %f\n", jans,
            pans);
    return WA;
  }
}
```

Cũng có thể viết bằng tệp tiêu đề [validate.h](https://github.com/Kattis/problemtools/blob/master/examples/different/output_validators/different_validator/validate.h) do Kattis Problem Tools cung cấp để thực hiện các chức năng phức tạp hơn.

## Tài liệu tham khảo

[^1]: [LibreOJ đã hỗ trợ trình kiểm tra testlib rồi!](https://loj.ac/article/124)
