author: cmpute, Henry-ZHR, ranwen, abc1763613206, billchenchina, chinggg, ChungZH, CoelacanthusHex, countercurrent-time, Dong Tsing-hsuen, Early0v0, Enter-tainer, F1shAndCat, Great-designer, hensier, HeRaNO, Hszzzx, imba-tjd, Ir1d, ksyx, lingxier, LovelyBuggies, Marcythm, mgt, Mooos-MoSheng, NachtgeistW, ouuan, Rottenwooood, shawlleyw, shuzhouliu, sshwy, SukkaW, Suyun514, Tiphereth-A, tLLWtG, wineee, wxh06, Xeonacid, yusancky, zyouxam, zzjjbb, jiangmuran, CuriosityQiu

## Về Python

Python là một ngôn ngữ thông dịch được sử dụng rộng rãi trên toàn thế giới. Nó cung cấp các cấu trúc dữ liệu bậc cao hiệu quả, hỗ trợ lập trình hướng đối tượng một cách đơn giản và hiệu quả, đồng thời cũng có thể được sử dụng trong lập trình thi đấu.

### Ưu điểm của Python

-   Python là một ngôn ngữ **thông dịch**: Python không cần biên dịch và liên kết, giúp giảm bớt các bước thao tác ở một mức độ nhất định.
-   Python là một ngôn ngữ **tương tác**: Trình thông dịch Python hỗ trợ thao tác tương tác, cho phép nhập và thực thi lệnh trực tiếp trên terminal.
-   Python **dễ học, dễ dùng**: Python cung cấp lượng lớn cấu trúc dữ liệu và cũng hỗ trợ phát triển các chương trình quy mô lớn.
-   Python **có tính tương thích cao**: Python hỗ trợ đồng thời các hệ điều hành Windows, macOS và Unix.
-   Python **có tính thực tiễn cao**: Từ nhập xuất đơn giản đến tính toán khoa học hay thậm chí các ứng dụng WEB lớn, đều có thể viết các chương trình Python phù hợp.
-   Python **ngắn gọn, dễ đọc**: Mã nguồn Python thường ngắn hơn mã nguồn của các ngôn ngữ khác khi thực hiện cùng một chức năng.
-   Python **hỗ trợ mở rộng**: Python có thể phát triển các chương trình C (tức CPython), hỗ trợ liên kết trình thông dịch Python với các ứng dụng viết bằng C, dùng Python để mở rộng và điều khiển ứng dụng đó.

### Lưu ý khi học Python

-   Các phiên bản Python được sử dụng chủ yếu hiện nay là Python 3.7 trở lên; Python 2 và Python 3 từ 3.6 trở về trước đã [không còn được hỗ trợ](https://devguide.python.org/versions/#unsupported-versions), nhưng vẫn được sử dụng trong một số hệ thống và mã nguồn cũ. Bài viết này sẽ **giới thiệu các phiên bản Python mới hơn**. Nếu gặp mã nguồn Python 2, bạn có thể thử dùng chương trình [`2to3`](https://docs.python.org/zh-cn/3/library/2to3.html) để chuyển đổi mã Python 2 sang Python 3.
-   Triết lý thiết kế và cấu trúc cú pháp của Python **khác biệt khá lớn so với một số ngôn ngữ khác**, ẩn đi nhiều chi tiết cấp thấp nên mang lại phong cách thực dụng và thanh lịch.
-   Python là ngôn ngữ thông dịch có tính động cao, do đó **tốc độ chạy chương trình tương đối chậm**, đặc biệt là khi sử dụng câu lệnh vòng lặp `for` tích hợp sẵn. Khi sử dụng Python, nên cố gắng tận dụng các hàm tích hợp như `filter`, `map` hoặc dùng cú pháp [List Comprehension](https://www.pythonforbeginners.com/basics/list-comprehensions-in-python) để nâng cao hiệu năng chương trình.

## Cài đặt môi trường

Xem tại [Python 3](../tools/compiler.md#python-3). Hoặc:

-   Windows: Bạn cũng có thể tải Python miễn phí và nhanh chóng từ Microsoft Store.

-   macOS/Linux: Phần lớn các bản phân phối Linux đã cài sẵn Python. Nếu chỉ định học cú pháp Python mà không có nhu cầu phát triển khác, không cần cài đặt thêm Python.

    ???+ warning "Lưu ý"
        Trên một số hệ thống cài đặt mặc định Python (chỉ việc cài đặt bằng trình quản lý gói, chẳng hạn như hệ thống Unix), bạn nên chạy `python3` trong terminal để mở trình thông dịch Python 3.[^ref1]

Ngoài ra, bạn cũng có thể quản lý toolchain và các gói Python thông qua những công cụ như venv, conda, Nix, v.v. để tạo môi trường ảo cô lập, tránh phát sinh vấn đề về phụ thuộc.

Là một ngôn ngữ thông dịch, cách thức thực thi của Python có sự khác biệt so với C++. Sự khác biệt này thường không thể hiện rõ khi lập trình bằng IDE, do đó ở đây cần nhấn mạnh các cách chạy chương trình khác nhau.

Khi gõ `python3` trong dòng lệnh hoặc vừa mở IDLE, bạn thực chất đang bước vào một môi trường lập trình tương tác, còn gọi là "REPL" (vòng lặp "Read - Eval - Print"). Người mới bắt đầu có thể nhập câu lệnh tại đây và thấy ngay kết quả, điều này giúp việc kiểm chứng cú pháp trở nên cực kỳ dễ dàng, và chúng ta cũng sẽ sử dụng rộng rãi hình thức này trong phần sau.

Nhưng nếu muốn viết một chương trình hoàn chỉnh, tốt nhất bạn nên tạo một tệp văn bản mới (thường có phần mở rộng `.py`), sau đó thực thi `python3 filename.py` trong dòng lệnh để chạy mã và xem kết quả.

### Phiên bản Python được cung cấp trên một số nền tảng

| Tên hệ thống / Phiên bản    | Phiên bản python        |
| --------------------------- | ----------------------- |
| Noi Linux 2.0               | 3.8.0, Include requests |
| Máy chấm Luogu              | 3.11.5, NumPy 1.25.2    |
| OJ dựa trên Hydro           | 3.8.0+ Include NumPy    |
| Ubuntu 22.04 (tích hợp sẵn) | 3.10.4                  |
| Microsoft Store             | Bản chính thức mới nhất |

???+ warning "Lưu ý"
    Bảng này có hiệu lực tại thời điểm viết bài (2025/01/15), khuyến nghị truy cập các nền tảng liên quan để kiểm tra lại.

Hiện tại các máy chủ mirror cache **mã nguồn** trong nước (Trung Quốc) chủ yếu là [Trạm Mirror Phần mềm Tự do và Mã nguồn mở Đại học Giao thông Bắc Kinh](https://mirror.bjtu.edu.cn/python/) và [Trạm Mirror Mã nguồn mở Huawei](https://repo.huaweicloud.com/python/), bạn có thể thử tải tệp cài đặt Python tại đó.

## Sử dụng `pip` để cài đặt thư viện bên thứ ba

Sức sống của Python phần lớn đến từ hệ sinh thái thư viện bên thứ ba phong phú; việc "gọi thư viện" là thao tác thường quy khi viết các chương trình thực dụng, và `pip` là chương trình được ưu tiên hàng đầu để cài đặt thư viện bên thứ ba. Kể từ phiên bản Python 3.4, trình cài đặt nhị phân của Python mặc định đã bao gồm nó.

Các thư viện bên thứ ba trong `pip` chủ yếu được lưu trữ trên [Python Package Index (PyPI)](https://pypi.org/), người dùng cũng có thể chỉ định các nền tảng lưu trữ thư viện bên thứ ba khác. Cách sử dụng có thể tham khảo [Hướng dẫn sử dụng PyPI mirror - Trạm Mirror Phần mềm Mã nguồn mở Đại học Thanh Hoa](https://mirrors.tuna.tsinghua.edu.cn/help/pypi/) cùng các tài liệu hướng dẫn khác. Bạn có thể tìm thêm các nguồn PyPI mirror trên [MirrorZ](https://mirrorz.org/list/pypi).

???+ info "Cài đặt một gói bằng trạm mirror mã nguồn mở Đại học Thanh Hoa"
    ```sh
    pip install -i https://mirrors.tuna.tsinghua.edu.cn/pypi/web/simple <some-package>
    ```

## Cú pháp cơ bản

Cú pháp của Python ngắn gọn và dễ hiểu, đồng thời cũng có rất nhiều tài liệu và hướng dẫn chính thức cũng như từ bên thứ ba. Ở đây chỉ giới thiệu một số đặc tính ngôn ngữ thực dụng đối với OIer; bạn có thể tìm hiểu thêm các hướng dẫn về Python trên các trang web như [Tài liệu Python](https://docs.python.org/zh-cn/3/) và [Python Wiki](https://wiki.python.org/moin/).

### Chú thích

Chú thích không ảnh hưởng đến việc chạy mã, nhưng giúp mã nguồn dễ hiểu và dễ sử dụng hơn.

```python
# Bắt đầu bằng ký tự # là chú thích một dòng

"""
Chuỗi nhiều dòng sẽ được bao bởi
ba dấu nháy (tức ba dấu nháy đơn hoặc ba dấu nháy kép),
nhưng cũng thường được dùng làm chú thích
"""
```

Chú thích không ảnh hưởng đến việc chạy mã. Chúng tôi khuyến khích thêm chú thích để mã nguồn dễ hiểu và dễ sử dụng hơn.

### Kiểu dữ liệu cơ bản

#### Mọi thứ đều là đối tượng

Trong Python, bạn không cần khai báo trước tên biến và kiểu dữ liệu của nó, chỉ cần gán trực tiếp là có thể tạo các biến thuộc nhiều kiểu khác nhau:

```pycon
>>> x = -3  # Không cần thêm dấu chấm phẩy ở cuối câu lệnh
>>> x
-3
>>> f = 3.1415926535897932384626; f  # Nếu thực sự muốn thêm dấu chấm phẩy cũng được, ở đây tiết kiệm được một dòng
3.141592653589793
>>> s1 = "O"
>>> s1  # Trong Python nháy kép và nháy đơn có tác dụng giống nhau
'O'
>>> b = 'A' == 65  # 'A' và 65 không cùng một kiểu dữ liệu, nên không bằng nhau
>>> b  # True, False đều viết hoa chữ cái đầu
False
>>> True + 1 == 2 and not False != 0  # Trong biểu thức Python phần lớn dùng từ khóa, nhưng cũng hỗ trợ ký hiệu
True
```

Nhưng điều này không có nghĩa là Python không có khái niệm về kiểu dữ liệu; thực tế trình thông dịch sẽ tự động suy luận kiểu biến dựa trên phép gán hoặc phép toán. Bạn có thể dùng hàm tích hợp `type()` để xem kiểu của các biến này:

```pycon
>>> type(x)
<class 'int'>
>>> type(f)
<class 'float'>
>>> type(s1)  # Xin lưu ý, đừng đặt tên chuỗi là str, nếu không đối tượng str sẽ bị ghi đè
<class 'str'>
>>> type(b)
<class 'bool'>
```

???+ note "[**Hàm tích hợp**](https://docs.python.org/zh-cn/3/library/functions.html) là gì?"
    Trong C/C++, nhiều hàm thường dùng được phân tán trong các tệp tiêu đề khác nhau, nhưng trình thông dịch Python đã tích hợp sẵn nhiều hàm thực dụng và phổ biến, có thể sử dụng trực tiếp mà không cần quan tâm đến sự tồn tại của thư viện. Tuy nhiên, tên của các hàm tích hợp này đa số là những từ thông dụng, bạn cần chú ý tránh đặt tên biến trùng với chúng, nếu không có thể gây ra kết quả kỳ lạ.

Như chúng ta đã thấy, Python tích hợp sẵn các kiểu số nguyên, số thực dấu phẩy động, string và kiểu boolean, có thể liên hệ tương đương với `int`, `float`, `string` và `bool` trong C++. Nhưng có một số điểm khác biệt rõ rệt, chẳng hạn như không có kiểu ký tự `char`, cũng không có kiểu `double` (nhưng `float` thực ra tương ứng với độ chính xác kép `double` trong C). Nếu cần tính toán dấu phẩy động chính xác hơn, có thể dùng mô-đun [decimal](https://docs.python.org/zh-cn/3/library/decimal.html) trong thư viện chuẩn; nếu cần dùng số phức, Python cũng tích hợp sẵn kiểu `complex` (và điều này cũng có nghĩa là tốt nhất đừng đặt tên biến là `complex`).
Có thể thấy các kiểu này đều bắt đầu bằng `class`, và đây chính là điểm mấu chốt khiến Python khác với C++: mọi dữ liệu trong chương trình Python đều được biểu diễn bởi đối tượng hoặc quan hệ giữa các đối tượng, hàm là đối tượng, bản thân kiểu dữ liệu cũng là đối tượng:

```pycon
>>> type(int)
<class 'type'>
>>> type(pow)  # Hàm tích hợp để tính lũy thừa, sẽ giới thiệu ở phần sau
<class 'builtin_function_or_method'>
>>> type(type)  # type() cũng là hàm tích hợp, nhưng hơi đặc biệt, nếu hứng thú có thể tự tra cứu
<class 'type'>
```

Có thể nhất thời bạn thấy những khái niệm này khó hiểu và chưa có tác dụng gì, vì vậy tạm thời chúng ta không đi sâu thêm. Trong các ví dụ sau này, có lẽ bạn sẽ dần cảm nhận được rằng các đối tượng của Python cung cấp những phương thức rất mạnh mẽ; khi lập trình chúng ta nên ưu tiên thao tác xoay quanh đối tượng thay vì thủ tục, điều này sẽ giúp mã nguồn trở nên gọn gàng và rõ ràng hơn.

#### Phép toán số học

Có người nói rằng bạn có thể coi Python cài trên máy mình như một chiếc máy tính đa năng, điều đó là sự thật.  
Trong chế độ tương tác, bạn có thể nhập một biểu thức sau dấu nhắc `>>>`, sử dụng các toán tử `+`, `-`, `*`, `/`, `%` để tính toán với số giống như phần lớn các ngôn ngữ khác (như C++), cũng có thể dùng `()` để nhóm theo tính kết hợp. Bạn đọc có thể tự thử nghiệm; ở đây chúng tôi chỉ trình bày phần khác biệt lớn so với C++:

```pycon
>>> 5.0 * 6  # Kết quả phép toán số thực là số thực
30.0
>>> 15 / 3  # Khác với C/C++, phép chia luôn trả về kiểu số thực float
5.0
>>> 5 / 100000  # Quá nhiều chữ số, kết quả hiển thị dưới dạng ký hiệu khoa học
5e-05
>>> 5 // 3 # Sử dụng phép chia nguyên (chia lấy sàn) sẽ làm tròn xuống, xuất ra kiểu số nguyên
1
>>> -5 // 3 # Tuân theo nguyên tắc làm tròn xuống, lưu ý điều này khác với C/C++
-2
>>> 5 % 3 # Chia lấy dư
2
>>> -5 % 3 # Kết quả chia lấy dư của số âm chắc chắn là số không âm, điểm này cũng khác C/C++, nhưng đều thỏa mãn (a//b)*b+(a%b)==a
1
>>> x = abs(-1e4)  # Hàm tích hợp tính giá trị tuyệt đối
>>> x += 1  # Không có toán tử tự tăng / tự giảm
>>> x  # Ký hiệu khoa học mặc định là float
10001.0
```

Qua thực hành trên có thể thấy phép chia (`/`) luôn trả về kiểu số thực (trong Python 2 trả về số nguyên). Nếu cần kết quả nguyên hoặc làm tròn xuống, có thể dùng phép chia nguyên (`//`). Tương tự, bạn cũng có thể dùng phép chia lấy dư (`%`) để tính phần dư như trong C++, và dạng ký hiệu khoa học cũng giống nhau.

Đặc biệt, Python chỉ cần dùng `**` là có thể thực hiện phép lũy thừa, ngoài ra còn cung cấp cách cài đặt hiệu quả của [Lũy thừa nhanh](../math/binary-exponentiation.md) thông qua hàm tích hợp `pow(a, b, mod)`.

```pycon
>>> 3 ** 4 # Phép lũy thừa
81
>>> 2 ** 512
13407807929942597099574024998205846127479365820592393377723561443721764030073546976801874298166903427690031858186486050853753882811946569946433649006084096
>>> pow(2, 512, int(1e4)) # Tức cách tính nhanh 2**512 % 10000, 1e4 là float nên cần ép sang int
4096
>>> 2048 ** 2048 # Thử số nguyên lớn trong IDLE xem sao?
>>> 0.1 + 0.1 + 0.1 - 0.3 == 0.  # Giống như C/C++, cần chú ý không được so sánh bằng trực tiếp với số thực
False
```

#### Kiểm tra kiểu dữ liệu

Có thể dùng `type(object)` để lấy kiểu của biến, ví dụ giá trị của `type(8)` và `type('a')` lần lượt là `<class 'int'>` và `<class 'str'>`.

#### [Nhập xuất cơ bản](https://docs.python.org/zh-cn/3/tutorial/inputoutput.html)

Việc nhập xuất trong Python chủ yếu được thực hiện qua các hàm tích hợp `input()` và `print()`, cách dùng của `print()` rất trực quan:

```pycon
>>> a = [1,2,3]; print(a[-1])  # Mặc định xuống dòng ở cuối khi in
3
>>> print(ans[0], ans[1])  # Có thể xuất ra số lượng biến tùy ý, mặc định ngăn cách bởi dấu cách
1 2
>>> print(a[0], a[1], end='')  # Đặt end='', để cuối dòng không xuống dòng
1 2>>>
>>> print(a[0], a[1], sep=', ')  # Đặt sep=', ', thay đổi kiểu ngăn cách
1, 2
>>> print(str(a[0]) + ', ' + str(a[1]))  # Kết quả xuất giống trên, nhưng ghép thủ công thành một chuỗi hoàn chỉnh
```

Hành vi của hàm `input()` gần giống với `getline()` trong C++, tức là đọc vào cả một dòng dưới dạng string và không có ký tự xuống dòng ở cuối.

```pycon
>>> s = input('请输入一串数字: '); s  # Khi tự debug có thể truyền chuỗi vào input() làm lời nhắc
请输入一串数字: 1 2 3 4 5 6
'1 2 3 4 5 6'
```

#### String (kiểu str) { #chuỗi-string }

Python 3 cung cấp kiểu string mạnh mẽ dựa trên [Unicode](https://docs.python.org/zh-cn/3/howto/unicode.html#unicode-howto), cách dùng tương tự `string` trong C++, một số khái niệm như ký tự thoát (escape character) cũng giống nhau. Ngoài việc nối bằng dấu cộng và truy cập theo chỉ số, nó còn hỗ trợ nhân với số `*` để lặp lại string và toán tử `in`.

```pycon
>>> s1 = "O"  # Cả nháy đơn và nháy kép đều có thể bọc chuỗi, đôi khi giúp tiết kiệm ký tự thoát
>>> s1 += 'I-Wiki'  # Để đồng bộ với C++, khuyến nghị dùng nháy kép
>>> 'OI' in s1  # Kiểm tra chuỗi con rất tiện lợi
True
>>> len(s1)  # Tương tự s.length() trong C++, nhưng tổng quát hơn
7
>>> s2 = """ 感谢你的阅读
... 欢迎参与贡献!
"""   # Chuỗi dùng ba dấu nháy có thể trải dài nhiều dòng
>>> s1 + s2 
'OI-Wiki 感谢你的阅读\n欢迎参与贡献!'
>>> print(s1 + s2)  # Ở đây dùng hàm print() để in chuỗi
OI-Wiki 感谢你的阅读
欢迎参与贡献!
>>> s2[2] * 2 + s2[3] + s2[-1]  # Chỉ số âm đếm từ bên phải, cộng thêm len(s), tương đương vành lớp thặng dư modulo n
'谢谢你!'
>>> s1[0] = 'o'  # str là kiểu bất biến, không thể sửa đổi tại chỗ, thực chất += cũng là tạo đối tượng mới
Traceback (most recent call last):
  File "<stdin>", line 1, in <module>
TypeError: 'str' object does not support item assignment
```

Python hỗ trợ nhiều kiểu dữ liệu phức hợp, có thể gộp các giá trị khác nhau lại với nhau. Phổ biến nhất là kiểu `list`, là một nhóm các giá trị được đặt trong cặp dấu ngoặc vuông và phân cách bởi dấu phẩy. Ví dụ, `[1, 2, 3]` và `['a','b','c']` đều là danh sách (list).

Ngoài chỉ số, string còn hỗ trợ *cắt lát (slicing)*, thiết kế của nó rất tinh tế, định dạng là `s[chỉ số đầu đóng : chỉ số cuối mở : bước nhảy]`:

```pycon
>>> s = 'OI-Wiki 感谢你的阅读\n欢迎参与贡献!'
>>> s[:8]  # Bỏ qua chỉ số đầu đóng thì bắt đầu từ đầu
'OI-Wiki '
>>> s[8:14]  # Cái hay của thiết kế nửa đóng nửa mở [8, 14), độ dài 14-8=6, lại nối khớp liền mạch với chuỗi trước
'感谢你的阅读'
>>> s[-4:]  # Bỏ qua chỉ số cuối mở thì kéo dài đến hết
'与贡献!'
>>> s[8:14:2]  # Bước nhảy là 2
'感你阅'
>>> s[::-1]  # Khi bước nhảy là -1, thu được chuỗi đảo ngược
'!献贡与参迎欢\n读阅的你谢感 ikiW-IO'
>>> s  # Nhưng chuỗi ban đầu không hề thay đổi
'OI-Wiki 感谢你的阅读\n欢迎参与贡献!'
```

Trong các phiên bản Python 3 mới nhất, string được mã hóa bằng Unicode, tức là string Python hỗ trợ đa ngôn ngữ.[^ref2] Trong Python, bạn có thể dùng hàm tích hợp `ord()` đối với một ký tự Unicode để chuyển nó thành mã Unicode tương ứng, và chuyển ngược lại bằng hàm tích hợp `chr()`. Trong C/C++, kiểu `char` cũng có thể chuyển đổi qua lại với mã ASCII tương ứng.

Nếu muốn chuyển số thành string tương ứng, có thể dùng hàm tích hợp `str()`, ngược lại có thể dùng `int()` và `float()`. Bạn có thể liên hệ với ép kiểu trong C/C++, nhưng dấu ngoặc không đặt ở tên kiểu mà đóng vai trò là một phần của lời gọi hàm bao quanh tham số.

Kiểu string của Python cung cấp rất nhiều phương thức mạnh mẽ, bao gồm tính chỉ số và số lần xuất hiện của một ký tự, chuyển đổi chữ hoa/thường, v.v. Ở đây không liệt kê hết, rất khuyến khích xem [Tài liệu chính thức](https://docs.python.org/zh-cn/3/library/stdtypes.html#text-sequence-type-str) để làm quen với các phương thức thường dùng; khi gặp thao tác xử lý string nên ưu tiên sử dụng các phương thức này thay vì tự viết lại.

### Tạo mảng

Các bạn chuyển từ C++ sang có thể chưa rõ cách tạo mảng trong Python, ở đây sẽ giới thiệu cú pháp khai báo "mảng". Cần nhấn mạnh rằng thực tế đang giới thiệu một vài [kiểu tuần tự (sequence types)](https://docs.python.org/zh-cn/3/library/stdtypes.html#iterator-types), có sự khác biệt bản chất với mảng của C, mà gần với `vector` trong C++ hơn.

#### Sử dụng `list`

Danh sách (`list`) có lẽ là kiểu tuần tự phổ biến nhất và mạnh mẽ nhất trong Python. Trong danh sách có thể chứa các phần tử thuộc kiểu bất kỳ, bao gồm cả danh sách lồng nhau, điều này phù hợp với định nghĩa "danh sách tổng quát" (generalized list) trong cấu trúc dữ liệu. Xin lưu ý đừng nhầm lẫn nó với danh sách liên kết đôi [`list`](./csl/sequence-container.md#list) trong C++ STL, do đó bài viết này sẽ dùng "danh sách" thay cho `list` để tránh gây hiểu nhầm.

```pycon
>>> []  # Tạo danh sách rỗng, lưu ý danh sách dùng ngoặc vuông
[]
>>> nums = [0, 1, 2, 3, 5, 8, 13]; nums  # Khởi tạo danh sách, lưu ý có thể in trực tiếp cả danh sách
[0, 1, 2, 3, 5, 8, 13]
>>> nums[0] = 1; nums  # Hỗ trợ truy cập theo chỉ số, hỗ trợ sửa đổi phần tử
[1, 1, 2, 3, 5, 8, 13]
>>> nums.append(nums[-2]+nums[-1]); nums  # append() giống push_back() của vector, cũng đều không có giá trị trả về
[1, 1, 2, 3, 5, 8, 13, 21]
>>> nums.pop()  # Lấy ra và trả về phần tử cuối, có thể dùng làm stack; thực ra còn có thể chỉ định vị trí, mặc định là cuối
21
>>> nums.insert(0, 1); nums  # Giống insert(position, val) của vector
[1, 1, 1, 2, 3, 5, 8, 13]
>>> nums.remove(1); nums  # Xóa phần tử theo giá trị (chỉ xóa phần tử xuất hiện đầu tiên), nếu không tồn tại sẽ báo lỗi
[1, 1, 2, 3, 5, 8, 13]
>>> len(nums)  # Tính độ dài danh sách, tương tự size() của vector, nhưng len() là hàm tích hợp
7
>>> nums.reverse(); nums  # Đảo ngược tại chỗ
[13, 8, 5, 3, 2, 1, 1]
>>> sorted(nums)  # Thu được danh sách đã sắp xếp
[1, 1, 2, 3, 5, 8, 13]
>>> nums  # Nhưng danh sách ban đầu chưa bị sắp xếp
[13, 8, 5, 3, 2, 1, 1]
>>> nums.sort(); nums  # Sắp xếp tại chỗ, có thể chỉ định tham số key làm tiêu chí sắp xếp
[1, 1, 2, 3, 5, 8, 13]
>>> nums.count(1)  # Tương tự std::count()
2
>>> nums.index(1)  # Trả về chỉ số của lần xuất hiện đầu tiên của giá trị, nếu không tồn tại sẽ báo lỗi
0
>>> nums.clear(); nums  # Giống clear() của vector
```

Các ví dụ trên đã cho thấy sự tương đồng giữa danh sách và `vector`; các thao tác thường dùng trong `vector` nói chung đều có thể tìm thấy phương thức tương ứng trong danh sách. Tuy nhiên, một số hàm như `len()`, `sorted()` lại xuất hiện dưới dạng hàm tích hợp, còn các hàm trong thuật toán STL như `find()`, `count()`, `max_element()`, `sort()`, `reverse()` trong Python lại trở thành phương thức của đối tượng, khi sử dụng cần chú ý phân biệt. Để biết thêm phương thức, vui lòng xem [Chi tiết về danh sách](https://docs.python.org/zh-cn/3/tutorial/datastructures.html#more-on-lists) trong tài liệu chính thức. Dưới đây sẽ trình bày một số tính năng mạnh mẽ của danh sách với tư cách là kiểu tuần tự cơ bản của Python:

Python hỗ trợ nhiều kiểu dữ liệu phức hợp, có thể gộp các giá trị khác nhau lại với nhau. Phổ biến nhất là kiểu `list`, là một nhóm các giá trị được đặt trong cặp dấu ngoặc vuông và phân cách bởi dấu phẩy. Ví dụ, `[1, 2, 3]` và `['a','b','c']` đều là danh sách.

```pycon
>>> lst = [1, '1'] + ["2", 3.0]  # Cộng trực tiếp hai danh sách tạo ra một danh sách mới
>>> lst  # Ở đây lưu các kiểu khác nhau chỉ để minh họa là làm được như vậy, nhưng đây không phải thói quen tốt
[1, '1', '2', 3.0]
>>> 3 in lst  # Thao tác kiểm tra thành viên rất hữu ích, chuỗi cũng có thao tác này và còn hỗ trợ kiểm tra chuỗi con
True
>>> [1, '1'] in lst  # Chỉ hỗ trợ kiểm tra từng thành viên đơn lẻ, không phát hiện "dãy con"
False
>>> lst[1:3] = [2, 3]; lst  # Cắt lát và gán giá trị, danh sách gốc bị sửa đổi
[1, 2, 3, 3.0]
>>> lst[::-1]  # Thu được danh sách mới đã đảo ngược
[3.0, 3, 2, 1]
>>> lst *= 2; lst  # Nhân với số để nối lặp lại
[1, 2, 3, 3.0, 1, 2, 3, 3.0]
>>> del lst[4:]; lst  # Cũng có thể viết lst[4:] = [], câu lệnh del không chỉ dùng để xóa phần tử trong chuỗi/danh sách
[1, 2, 3, 3.0]
```

Các ví dụ trên trình bày một số thao tác thường dùng của danh sách với tư cách là một kiểu tuần tự. Có thể thấy nhiều thao tác như cắt lát tương đồng với string, nhưng string là "kiểu tuần tự bất biến" còn danh sách là "kiểu tuần tự khả biến", nên có thể sửa đổi danh sách một cách linh hoạt qua phép cắt lát. Trong C/C++, chúng ta thường xử lý mảng ký tự bằng vòng lặp; dưới đây sẽ trình bày cách sử dụng ["List Comprehension" (Biểu thức tạo danh sách)](https://docs.python.org/3/tutorial/datastructures.html#list-comprehensions) để chuyển đổi qua lại giữa string và danh sách:

```pycon
>>> # Tạo một mảng số nguyên trên đoạn [65, 70), range cũng là một kiểu dữ liệu, có thể coi là nửa khoảng đóng trái mở phải, tham số thứ ba là bước nhảy có thể bỏ qua
>>> nums = list(range(65,70))  # Nhớ bọc thêm một lớp list() bên ngoài range
[65, 66, 67, 68, 69]
>>> lst = [chr(x) for x in nums]  # Cấu trúc điển hình của list comprehension, [exp for var in iterable if cond]
>>> lst  # Hai câu lệnh trên có thể gộp thành [chr(x) for x in range(65,70)]
['A', 'B', 'C', 'D', 'E']
>>> s = ''.join(lst); s # Dùng chuỗi rỗng '' nối các phần tử trong danh sách tạo thành chuỗi mới
'ABCDE'
>> list(s)  # Chuỗi tạo thành danh sách ký tự
['A', 'B', 'C', 'D', 'E']
>>> # Nếu bạn không biết có phương thức s.lower() thì có thể sẽ viết ra biểu thức "bình mới rượu cũ" như dưới đây
>>> ''.join([chr(ord(ch) - 65 + 97) for ch in s if ch >= 'A' and ch <= 'Z'])  
'abcde'
```

Dưới đây minh họa một số tình huống thường gặp hơn trong OI, ví dụ như "mảng" hai chiều:

```pycon
>>> vis = [[0] * 3] * 3  # Tạo mảng 3*3 toàn số 0
>>> vis 
[[0, 0, 0], [0, 0, 0], [0, 0, 0]]
>>> vis[0][0] = 1; vis  # Sao lại sửa cả các hàng khác thế này?
[[1, 0, 0], [1, 0, 0], [1, 0, 0]]
>>> # Trước tiên hãy xem phép gán danh sách một chiều
>>> a1 = [0, 0, 0]; a2 = a1; a3 = a1[:]  # Danh sách cũng có thể được gán trực tiếp cho biến mới
>>> a1[0] = 1; a1  # Sửa danh sách a1, có vẻ bình thường
[1, 0, 0]
>>> a2  # Sao a2 cũng bị thay đổi rồi
[1, 0, 0]
>>> a3  # a3 không thay đổi
[0, 0, 0]
>>> id(a1) == id(a2) and id(a1) != id(a3)  # Hàm tích hợp id() trả về "giá trị định danh" của đối tượng, có thể liên hệ với địa chỉ, địa chỉ giống nhau nghĩa là cùng một đối tượng
True
>>> vis2 = vis[:]  # Sao chép một danh sách hai chiều
>>> vis[0][1] = 2; vis  # vis sẽ bị sửa hàng loạt
>>> [[1, 2, 0], [1, 2, 0], [1, 2, 0]]
>>> vis2  # Nhưng vis2 dù sao chép bằng cắt lát vẫn bị sửa
>>> [[1, 2, 0], [1, 2, 0], [1, 2, 0]]
>>> id(vis) != id(vis2)  # vis và vis2 không phải cùng một đối tượng
True
>>> # vis2 tuy không phải tham chiếu của vis, nhưng các hàng tương ứng bên trong đều trỏ tới cùng một đối tượng
>>> [id(vis[i]) == id(vis2[i]) for i in range(3)]
[True, True, True]
>>> # Nhìn lại bản thân danh sách hai chiều
>>> [id(x) for x in vis]  # Con số cụ thể khác ở đây nhưng ba giá trị chắc chắn giống nhau, chứng tỏ là ba đối tượng giống hệt nhau
[139760373248192, 139760373248192, 139760373248192]
```

Cần chú ý rằng phép gán trong Python chỉ truyền tham chiếu chứ không tạo ra giá trị mới. Bạn có thể tạo các biến thuộc nhiều kiểu khác nhau rồi gán cho biến mới để kiểm chứng thấy giá trị định danh của cả hai là giống nhau; chẳng qua đến bây giờ chúng ta mới giới thiệu một kiểu khả biến là danh sách, còn khi gán giá trị mới cho các kiểu bất biến như số, string thì thực chất đã tạo ra đối tượng mới, nên biến trước và biến sau không ảnh hưởng lẫn nhau. Nhưng danh sách là kiểu khả biến, nên khi ta sửa một phần tử của danh sách, danh sách kia do trỏ tới cùng một đối tượng nên cũng bị sửa theo. Việc tạo mảng hai chiều cũng tương tự: trong ví dụ, việc dùng phép nhân để tạo danh sách hai chiều tương đương với lặp lại danh sách một chiều `[0]*3` thành 3 lần, nên thao tác lên một trong các danh sách đó sẽ đồng thời ảnh hưởng tới hai danh sách còn lại. Khi gán danh sách hai chiều cho biến khác, kể cả có sao chép bằng cắt lát, đó cũng chỉ là "sao chép nông" (shallow copy), các phần tử bên trong vẫn trỏ tới cùng một đối tượng. Để giải quyết vấn đề này cần dùng [`deepcopy`](https://docs.python.org/3/library/copy.html) trong thư viện chuẩn, hoặc cố gắng tránh gán nguyên cả danh sách hai chiều. Tuy nhiên, việc tránh tạo các danh sách trùng lặp khi khởi tạo danh sách hai chiều khá đơn giản, chỉ cần dùng "List Comprehension":

```pycon
>>> vis1 = [[0] * 3 for _ in range(3)]  # Đặt biến đếm vòng lặp không dùng tới là dấu gạch dưới _ là một thông lệ
>>> # Nhưng trong REPL, _ mặc định đại diện cho kết quả xuất ra của biểu thức trước đó, nên cũng có thể dùng hai dấu gạch dưới
>>> vis1
[[0, 0, 0], [0, 0, 0], [0, 0, 0]]
>>> [id(x) for x in vis1]  # Con số cụ thể khác ở đây nhưng ba giá trị chắc chắn khác nhau, chứng tỏ là ba đối tượng khác nhau
[139685508981248, 139685508981568, 139685508981184]
>>> vis1[0][0] = 1
[[1, 0, 0], [0, 0, 0], [0, 0, 0]]
>>> a2[0][0] = 10  # Truy cập và gán giá trị cho mảng hai chiều
```

Chúng ta chưa giảng cách dùng vòng lặp mà đã giới thiệu trước list comprehension, đó là do Python là ngôn ngữ thông dịch có tính động cao, nên việc chạy chương trình có rất nhiều chi phí phụ trội. Đặc biệt là **vòng lặp for trong Python chạy chậm kinh khủng**. Vì vậy khi dùng Python, nếu muốn đạt hiệu năng cao, hãy cố gắng dùng list comprehension hoặc các hàm tích hợp như `filter`, `map` để thao tác trực tiếp trên toàn bộ dãy nhằm tránh vòng lặp; tất nhiên điều này vẫn tùy thuộc vào bài toán cụ thể.

#### Sử dụng NumPy

??? note "NumPy là gì"
    [NumPy](https://numpy.org/) là thư viện tính toán khoa học nổi tiếng của Python, cung cấp các phép toán số học và ma trận hiệu năng cao. Khi thử nghiệm nguyên mẫu thuật toán, có thể tận dụng NumPy để tránh phải tự viết tay các thuật toán như sắp xếp, tìm cực trị, v.v. Cấu trúc dữ liệu cốt lõi của NumPy là `ndarray`, tức mảng $n$ chiều, được lưu trữ liên tiếp trong bộ nhớ và có độ dài cố định. Ngoài ra lõi của NumPy được viết bằng C nên hiệu suất tính toán rất cao. Tuy nhiên cần lưu ý rằng nó không phải một phần của thư viện chuẩn; có thể cài đặt bằng `pip install numpy`, nhưng không đảm bảo có sẵn trong môi trường phòng thi OI (xem [Phiên bản Python](#phiên-bản-python-được-cung-cấp-trên-một-số-nền-tảng) ở đầu bài).

Đoạn mã dưới đây giới thiệu cách tạo và truy cập mảng nhiều chiều bằng NumPy.

```pycon
>>> import numpy as np  # Vui lòng tự tìm hiểu ý nghĩa và cách dùng của import
>>> np.empty(3) # Tạo mảng rỗng dung lượng 3, lưu ý không khởi tạo về 0
array([0.00000000e+000, 0.00000000e+000, 2.01191014e+180])
>>> np.zeros((3, 3)) # Tạo mảng 3*3, và khởi tạo về 0
array([[0., 0., 0.],
       [0., 0., 0.],
       [0., 0., 0.]])
>>> a1 = np.zeros((3, 3), dtype=int) # Tạo mảng số nguyên 3×3
>>> a1[0][0] = 1 # Truy cập và gán giá trị
>>> a1[0, 0] = 1 # Cú pháp thân thiện hơn
>>> a1.shape # Hình dạng của mảng
(3, 3)

>>> a1[:2, :2] # Lấy ma trận con gồm 2 hàng đầu, 2 cột đầu, không sao chép
array([[1, 0],
       [0, 0]])

>>> a1[:, [0, 2]] # Lấy cột thứ 1 và thứ 3, không sao chép
array([[1, 0],
       [0, 0],
       [0, 0]])
>>> np.max(a1) # Lấy giá trị lớn nhất của mảng
1
>>> a1.flatten() # Làm phẳng mảng
array([1, 0, 0, 0, 0, 0, 0, 0, 0])

>>> np.sort(a1, axis = 1) # Sắp xếp mảng theo chiều hàng, trả về kết quả đã sắp xếp
array([[0, 0, 1],
       [0, 0, 0],
       [0, 0, 0]])
>>> a1.sort(axis = 1) # Sắp xếp tại chỗ mảng theo chiều hàng
```

#### Sử dụng `array`

[`array`](https://docs.python.org/zh-cn/3/library/array.html) là một loại mảng số hiệu quả do thư viện chuẩn Python cung cấp, có thể biểu diễn một cách nhỏ gọn mảng các giá trị kiểu cơ bản, nhưng không hỗ trợ lồng mảng và cũng rất ít thấy người dùng đến nó; ở đây chỉ nhắc qua.

Nếu không có giải thích đặc biệt, "mảng" xuất hiện ở phần sau nói chung đều chỉ "danh sách".

### [Nhập xuất](https://docs.python.org/zh-cn/3/tutorial/inputoutput.html)

Nhập xuất trong Python chủ yếu được thực hiện thông qua các hàm tích hợp `input()` và `print()`. Phần trước đã giới thiệu qua, dưới đây giới thiệu cách dùng nâng cao.

#### Xuất có định dạng

Trong lập trình thi đấu thường chỉ liên quan đến xuất số và string cơ bản, `print()` về cơ bản đã đủ; chỉ khi liên quan đến số chữ số phần thập phân của số thực mới cần dùng xuất string có định dạng. Có ba cách định dạng: cách đầu tiên và cũng cũ nhất là dùng toán tử `%` theo phong cách `printf()`; cách khác là tận dụng [hàm `format`](https://docs.python.org/3/library/string.html#formatstrings); cách thứ ba là [f-string](https://docs.python.org/zh-cn/3/tutorial/inputoutput.html#formatted-string-literals) mới thêm từ Python 3.6, ngắn gọn nhất nhưng không đảm bảo phiên bản Python ở phòng thi đủ mới. Giải thích chi tiết phong phú có thể tham khảo [trang web này](https://www.python-course.eu/python3_formatted_output.php). Mặc dù phương thức `format()` được khuyến nghị hơn, nhưng để có trải nghiệm gần với C, dưới đây chỉ minh họa cách cũ tương tự `printf()`:

```pycon
>>> pi = 3.1415926; print('%.4f' % pi)   # Định dạng là %[flags][width][.precision]type
3.1416
>>> '%.4f - %8f = %d' % (pi, 0.1416, 3)  # Nhiều tham số bên phải được bọc bằng (), phần sau sẽ thấy thực chất là "tuple"
'3.1416 - 0.141600 = 3'
```

#### Hàm `split()`

Hành vi của hàm `input()` gần giống `getline()` trong C++, tức là đọc vào cả một dòng dưới dạng string và không có ký tự xuống dòng ở cuối. Nhưng trong lập trình thi đấu, dạng dữ liệu vào phổ biến là nhập nhiều giá trị trên một dòng, do đó cần sử dụng phương thức `split()` của string kết hợp với list comprehension để thu được danh sách chứa các kiểu giá trị số. Dưới đây lấy ví dụ nhập $n$ số tính trung bình cộng để minh họa cách đọc vào "mảng":

```pycon
>>> s = input('请输入一串数字: '); s  # Khi tự debug có thể truyền chuỗi vào input() làm lời nhắc
请输入一串数字: 1 2 3 4 5 6
'1 2 3 4 5 6'
>>> a = s.split(); a
['1', '2', '3', '4', '5', '6']
>>> a = [int(x) for x in a]; a
[1, 2, 3, 4, 5, 6]
>>> # Quá trình nhập trên có thể viết thành một dòng a = [int(x) for x in input().split()]
>>> sum(a) / len(a)  # sum() là hàm tích hợp
3.5
```

Đôi khi đề bài sẽ nhập cố định vài số trên mỗi dòng, chẳng hạn như điểm đầu, điểm cuối, trọng số của cạnh; nếu chỉ dùng phương pháp trên thì chỉ có thể mỗi lần đọc vào mảng rồi gán giá trị theo chỉ số. Lúc này có thể dùng tính năng "giải nén (unpacking)" của Python để gán cùng lúc nhiều biến:

```pycon
>>> u, v, w = [int(x) for x in input().split()]
1 2 4
>>> print(u,v,w)
1 2 4
```

Trong các bài toán thường gặp trường hợp nhập $N$ dòng; dù chúng ta chưa giảng câu lệnh vòng lặp cơ bản nhất, nhưng thao tác tuần tự mạnh mẽ của Python có thể xử lý dữ liệu nhập nhiều dòng mà không cần dùng vòng lặp. Dưới đây giả sử đọc lần lượt điểm đầu, điểm cuối, trọng số của từng cạnh vào ba mảng:

```pycon
>>> N = 4; mat = [[int(x) for x in input().split()] for i in range(N)]
1 3 3 
1 4 1 
2 3 4 
3 4 1 
>>> mat  # Trước tiên đọc vào mảng hai chiều theo hàng
[[1, 3, 3], [1, 4, 1], [2, 3, 4], [3, 4, 1]]
>>> u, v, w = map(list, zip(*mat))   
# * giải nén mat để thu được nhiều danh sách bên trong
# zip() gom các phần tử tương ứng trong nhiều danh sách thành tuple, thu được một iterator
# map(list, iterable) chuyển các phần tử trong dãy (ở đây là tuple) thành danh sách
>>> print(u, v, w)  # Trực tiếp giải nén iterator thu được từ map(), gán lần lượt cho u, v, w
[1, 1, 2, 3] [3, 4, 3, 4] [3, 1, 4, 1]
```

Chương trình trên thực chất tương đương với việc đọc vào một ma trận $N$ hàng 3 cột trước, sau đó chuyển vị nó thành ma trận 3 hàng $N$ cột, tức là trong danh sách ngoài cùng lồng 3 danh sách, cuối cùng gán lần lượt 3 danh sách đại diện cho điểm đầu, điểm cuối, trọng số cho `u, v, w`. Hàm tích hợp [`zip()`](https://docs.python.org/zh-cn/3/library/functions.html#zip) có thể ghép các phần tử tương ứng trong nhiều dãy có cùng độ dài vào trong "tuple", tạo thành một dãy mới. Còn `map()` thực chất là một thao tác của lập trình hàm, nó áp dụng một hàm cho trước lên các phần tử của dãy do `zip()` sinh ra; ở đây chính là dùng `list()` để biến tuple thành danh sách. Bạn có thể tự luyện tập sử dụng `*` và [`zip()`](https://docs.python.org/zh-cn/3/library/functions.html#zip), [`map()`](https://docs.python.org/zh-cn/3/library/functions.html#map) để hiểu rõ ý nghĩa của chúng. Lưu ý rằng trong Python 3, `zip()` và `map()` không còn trả về danh sách nữa mà trả về iterator; ở đây tạm chưa giải thích sự khác biệt giữa chúng, bạn có thể coi iterator có thể sinh ra từng phần tử trong danh sách, bọc `list()` bên ngoài iterator là có thể tạo ra danh sách.

#### [Đọc ghi tệp](https://docs.python.org/3/reference/compound_stmts.html#the-with-statement)

Hàm tích hợp [`open()`](https://docs.python.org/3/library/functions.html#open) của Python được dùng để đọc ghi tệp. Để tránh xảy ra lỗi trong quá trình đọc ghi khiến tệp không được đóng bình thường, ở đây chỉ giới thiệu cách đọc ghi an toàn sử dụng câu lệnh [`with`](https://docs.python.org/3/reference/compound_stmts.html#the-with-statement):

```python
a = []
with open("in.txt") as f:
    N = int(f.readline())  # Đọc N ở dòng đầu tiên
    a[len(a) :] = [[int(x) for x in f.readline().split()] for i in range(N)]

with open("out.txt", "w") as f:
    f.write("1\n")
```

Có rất nhiều hàm liên quan đến đọc ghi tệp, phù hợp với các tình huống khác nhau; do các kỳ thi OI vẫn chưa hỗ trợ sử dụng Python nên ở đây xin lược bớt.

### [Luồng điều khiển](https://docs.python.org/zh-cn/3/tutorial/controlflow.html)

Mặc dù chúng ta đã học nhiều đặc tính của Python, nhưng các đoạn mã Python được trình bày từ đầu đến giờ đều là câu lệnh một dòng, điều này che lấp sự khác biệt lớn về phong cách viết mã giữa Python và C: thứ nhất, Python không dùng `{}` mà dùng thụt lề để biểu thị cấu trúc khối; nếu thụt lề không thẳng hàng sẽ báo lỗi ngay lập tức, nếu dùng lẫn tab và dấu cách cũng sẽ báo lỗi; thứ hai, nơi bắt đầu cấu trúc khối như câu lệnh `if` và `for` phải có dấu hai chấm `:` ở cuối dòng. Điều này giúp ích cho khả năng đọc hiểu của mã nguồn, nhưng có thể bạn sẽ nhớ trải nghiệm tự do kiểu C, suy cho cùng việc sao chép dán mà bị mất thụt lề rồi phải căn chỉnh lại thủ công cũng khá phiền toái.

#### Cấu trúc vòng lặp

List comprehension có thể hoàn thành thao tác hàng loạt một cách hiệu quả trên một dòng, nhưng đôi khi để ép dòng chúng ta đã tỏ ra quá gượng ép; trong nhiều tình huống vẫn chỉ có thể dùng cấu trúc vòng lặp. Vì vậy chúng ta lại lấy ví dụ đọc nhiều dòng dữ liệu để minh họa cách viết vòng lặp trong Python:

```python
# Lưu ý từ bây giờ chúng ta không dùng REPL nữa, vui lòng tự sao chép dữ liệu nhiều dòng
u, v, w = ([] for i in range(3))  # Gán nhiều biến
for i in range(4):  # Ở đây giả sử nhập 4 dòng dữ liệu
    _u, _v, _w = [int(x) for x in input().split()]
    u.append(_u), v.append(_v), w.append(_w)
    # Không thể thực hiện thao tác tương tự cin >> u[i] >> v[i] >> w[i], vì chắc chắn vượt quá độ dài hiện tại của danh sách
    # Tất nhiên bạn có thể chọn khởi tạo danh sách toàn 0 có độ dài MAXN, nhưng cần nhớ độ dài thực tế và xóa các phần tử thừa
print(u, v, w)
```

Cần lưu ý rằng vòng lặp `for` trong Python có sự khác biệt khá lớn so với C/C++, tác dụng của nó tương tự như ["vòng lặp for dựa trên phạm vi (range-based for loop)"](./new.md#vòng-lặp-for-dựa-trên-phạm-vi-range-based-for-loop) được giới thiệu trong C++ 11, bản chất là lặp qua các phần tử trong một dãy. Ví dụ muốn viết vòng lặp duyệt chỉ số mảng thì cần lặp qua `range(len(lst))`, chứ không thực sự định nghĩa điều kiện bắt đầu và kết thúc, nên khi sử dụng không linh hoạt bằng C/C++.

Dưới đây dùng vòng lặp `while` để minh họa cách xử lý dữ liệu nhập không xác định trước số dòng:

```python
u, v, w = [], [], []  # Gán nhiều biến, thực chất giống trên
s = input()  # Lưu ý trong Python câu lệnh gán không thể đặt trong biểu thức điều kiện
while s:  # Không thể viết như C là while(!scanf())
    # Dùng ghép lát cắt để tránh append(), lưu ý trong list comprehension lại lồng thêm danh sách
    u[len(u) :], v[len(v) :], w[len(w) :] = [[int(x)] for x in s.split()]
    s = input()
# Sau khi Python 3.8 giới thiệu toán tử hải mã (walrus operator), bạn có thể tiết kiệm hai dòng, nhưng môi trường phòng thi rất có thể không hỗ trợ
while s := input():
    u[len(u) :], v[len(v) :], w[len(w) :] = [[int(x)] for x in s.split()]
print(u, v, w)
```

#### Cấu trúc rẽ nhánh

Tương tự như C/C++, một số khác biệt về mặt hình thức đều được minh họa trong ví dụ dưới đây. Ngoài ra cần chú ý trong biểu thức điều kiện không được phép dùng toán tử gán (Python 3.8 trở lên có thể dùng [`:=`](https://www.python.org/dev/peps/pep-0572/)), cũng như [không có câu lệnh switch](https://docs.python.org/zh-cn/3/faq/design.html#why-isn-t-there-a-switch-or-case-statement-in-python).

```python
# Hai bên biểu thức điều kiện không có ngoặc tròn
if 4 >= 3 > 2 and 3 != 5 == 5 != 7:
    print("关系运算符可以连续使用")
    x = None or [] or -2
    print("&&  ||  !", "与  或  非", "and or not", sep="\n")
    print("善用 and/or 可节省行数")
    if not x:
        print("负数也是 True，不执行本句")
    elif x & 1:
        print("用 elif 而不是 else if\n" "位运算符与 C 相近，偶数&1 得 0，不执行本句")
    else:
        print("也有三目运算符") if x else print("注意结构")
```

#### Xử lý ngoại lệ

Mặc dù C++ có [khối try](https://zh.cppreference.com/w/cpp/language/try_catch) để xử lý ngoại lệ, nhưng trong lập trình thi đấu thường không bao giờ dùng đến; còn trong Python thì phổ biến phong cách [EAFP](https://docs.python.org/zh-cn/3/glossary.html#term-eafp), do đó trong mã nguồn có thể sử dụng rất nhiều câu lệnh [`try-except`](https://docs.python.org/zh-cn/3/reference/compound_stmts.html#the-try-statement). Ở phần sau khi giới thiệu cấu trúc `dict` cũng sẽ dùng đến, ở đây minh họa:

```python
s = "OI-wiki"
pat = "NOIP"
x = s.find(pat)  # find() không tìm thấy trả về -1
try:
    y = s.index(pat)  # index() không tìm thấy thì ném ra lỗi
    print(y)  # Câu lệnh này bị bỏ qua
except ValueError:
    print("没找到")
    try:
        print(y)  # Lúc này y chưa được định nghĩa, nên lại ném ra lỗi
    except NameError as e:
        print("无法输出 y")
        print("原因:", e)
```

### Container tích hợp

Python tích hợp sẵn nhiều kiểu container mạnh mẽ; chỉ khi sử dụng thành thạo và nắm rõ đặc điểm của chúng mới có thể thực sự giúp Python phát huy tác dụng trong lập trình thi đấu. Ngoài `list` (danh sách) đã giới thiệu chi tiết ở trên, còn có các kiểu `tuple` (bộ), [`dict`](https://docs.python.org/zh-cn/3/library/stdtypes.html#mapping-types-dict) (từ điển) và `set` (tập hợp).

Có thể hiểu đơn giản tuple là danh sách bất biến, nhưng vẫn cần chú ý hàm ý của "bất biến": nếu một phần tử nào đó trong tuple là kiểu khả biến, chẳng hạn như danh sách, thì vẫn có thể sửa đổi giá trị của danh sách đó; tuple lưu trữ tham chiếu tới danh sách, nên bản thân tuple không hề thay đổi. Ưu điểm của tuple là chi phí thấp hơn và "[có thể băm (hashable)](https://docs.python.org/zh-cn/3/glossary.html)", điều này rất hữu ích khi tạo từ điển và tập hợp.

```python
tup = tuple([[1, 2], 4])  # Tạo tuple từ danh sách
# Tương đương với tup = ([1,2], 4)
tup[0].append(3)
print(tup)
a, b = 0, "I-Wiki"  # Gán nhiều biến thực chất là giải nén tuple
print(id(a), id(b))
b, a = a, b
print(id(a), id(b))  # Bạn sẽ thấy giá trị id của a, b lúc này đã hoán đổi cho nhau
# Điều này càng chứng minh trong Python, biến giống như tên gọi hơn, phép gán chỉ là khiến nó đại diện cho đối tượng
```

Từ điển (dict) giống như [`map`](./csl/associative-container.md#map) trong C++ STL (lưu ý phân biệt với hàm tích hợp [`map()`](https://docs.python.org/zh-cn/3/library/functions.html#map) trong Python), dùng để lưu trữ các cặp khóa-giá trị (key-value), hình thức tương tự [JSON](https://docs.python.org/3/library/json.html). Tuy nhiên trong JSON, khóa bắt buộc phải là string và được bọc trong dấu nháy kép, còn từ điển thì linh hoạt và mạnh mẽ hơn: mọi đối tượng có thể băm đều có thể làm khóa của từ điển. Cần lưu ý rằng sau vài lần cập nhật phiên bản Python, đặc tính của từ điển đã có nhiều thay đổi, bao gồm thứ tự của các phần tử bên trong, v.v., vui lòng tự tìm hiểu thêm.

```python
dic = {"key": "value"}  # Dạng cơ bản
dic = {
    chr(i): i for i in range(65, 91)
}  # Ánh xạ từ chữ cái in hoa sang mã ASCII tương ứng, chú ý cách ngắt câu
dic = dict(zip([chr(i) for i in range(65, 91)], range(65, 91)))  # Hiệu quả giống trên
dic = {
    dic[k]: k for k in dic
}  # Đảo ngược cặp khóa-giá trị, for k in dic lặp qua các khóa của nó
dic = {
    v: k for k, v in dic.items()
}  # Tác dụng giống dòng trên, dic.items() lưu từng cặp khóa-giá trị dưới dạng tuple
dic = {
    k: v for k, v in sorted(dic.items(), key=lambda x: -x[1])
}  # Sắp xếp ngược từ điển theo giá trị, có dùng biểu thức lambda

print(dic["A"])  # Trả về mục có khóa là 'A' trong dic, ở đây giá trị là 65
dic["a"] = (
    97  # Đặt d[key] thành value, nếu trong từ điển chưa có key thì chèn trực tiếp
)
if "b" in dic:  # Phong cách LBYL (Look Before You Leap)
    print(
        dic["b"]
    )  # Nếu trong từ điển không có khóa này sẽ báo lỗi, nên kiểm tra trước
else:
    dic["b"] = 98

# Tình huống kinh điển: Thống kê số lần xuất hiện
# Khóa mới chưa tồn tại trong từ điển gốc, cần xử lý thêm
try:  # Phong cách EAFP (Easier to Ask for Forgiveness than Permission)
    cnter[key] += 1
except KeyError:
    cnter[key] = 1
```

Tập hợp (`set`) giống như [`set`](./csl/associative-container.md#set) trong C++ STL, không lưu trữ các phần tử trùng lặp, có thể coi là từ điển chỉ lưu khóa. Cần chú ý cả tập hợp và từ điển đều được bọc bởi `{}`, nhưng chỉ dùng `{}` đơn thuần sẽ tạo ra từ điển rỗng chứ không phải tập hợp rỗng; ở đây không đưa ra ví dụ thêm nữa.

### Viết hàm

Định nghĩa hàm trong Python không cần chỉ định kiểu tham số và kiểu giá trị trả về, vô hình trung giúp thí sinh OI giảm bớt lượng mã nguồn.

```python
def add(a, b):
    return a + b  # Ưu thế của kiểu động, a và b cũng có thể là chuỗi


def add_no_swap(a, b):
    print("in func #1:", id(a), id(b))
    a += b
    b, a = a, b
    print("in func #2:", id(a), id(b))  # a, b đã hoán đổi
    return (
        a,
        b,
    )  # Trả về nhiều giá trị, thực chất là trả về tuple, có thể giải nén để nhận


lst1 = [1, 2]
lst2 = [3, 4]
print("outside func #1:", id(lst1), id(lst2))
add_no_swap(lst1, lst2)
# Bên ngoài hàm lst1, lst2 không hề hoán đổi
print("outside func #2:", id(lst1), id(lst2))
# Nhưng giá trị thực sự đã thay đổi
print(lst1, lst2)
```

#### Tham số mặc định

Tham số hàm trong Python rất linh hoạt, có tham số từ khóa (keyword arguments), tham số biến thiên (variadic arguments), v.v., nhưng trong lập trình thi đấu tác dụng của những đặc tính này không lớn lắm. Ở đây chỉ giới thiệu tham số mặc định, vì C++ cũng có tham số mặc định, và khi dùng tham số mặc định trong Python rất dễ gặp bẫy. Ví dụ như đoạn mã sau:

```python
def append_to(element, to=[]):
    to.append(element)
    return to


lst1 = append_to(12)
lst2 = append_to(42)
print(lst1, lst2)

# Bạn có thể nghĩ kết quả xuất ra là [12] [42]
# Nhưng kết quả chạy thực tế lại là [12, 42] [12, 42]
```

Sở dĩ xuất hiện kết quả trên là vì giá trị của tham số mặc định chỉ được gán một lần duy nhất khi định nghĩa hàm; đối với các đối tượng khả biến (như danh sách, từ điển, tập hợp), mọi lần gọi đều sẽ dùng chung một đối tượng đó, `lst1` và `lst2` thực chất đều trỏ tới cùng một đối tượng danh sách mặc định trong bộ nhớ. Do đó, sau lần gọi thứ hai, nội dung của danh sách dùng chung này bị sửa thành `[12, 42]`. Vì vậy giá trị tham số mặc định của hàm nên được đặt thành đối tượng bất biến; dùng `None` để giữ chỗ là một thực hành tốt nhất (best practice):

```python
def append_to(element, to=None):
    if to is None:
        to = []
    to.append(element)
    return to


lst1 = append_to(12)
lst2 = append_to(42)
print(lst1, lst2)

# Kết quả chạy là [12] [42]
```

#### Chú thích kiểu (Type Annotations)

Python là một ngôn ngữ kiểm tra kiểu động, xử lý kiểu một cách linh hoạt nhưng ngầm định; trình thông dịch chỉ kiểm tra xem kiểu có đúng hay không vào lúc chạy (runtime), đồng thời cho phép thay đổi kiểu của biến trong lúc chạy. Tục ngữ nói "kiểu động sướng một lúc, tái cấu trúc mã thì đi thẳng ra lò hỏa táng", một số lỗi trong chương trình có thể đến lúc chạy mới bộc lộ:

```pycon
>>> if False:
...     1 + "two"  # This line never runs, so no TypeError is raised
... else:
...     1 + 2
...
3

>>> 1 + "two"  # Now this is type checked, and a TypeError is raised
TypeError: unsupported operand type(s) for +: 'int' and 'str'
```

Từ Python 3.5 trở đi đã đưa vào chú thích kiểu (type annotations), cho phép thiết lập kiểu cho tham số và giá trị trả về của hàm, nhưng chỉ mang tính chất gợi ý chứ không có tác dụng ràng buộc thực tế; cần có công cụ kiểm tra tĩnh mới loại trừ được loại lỗi này (ví dụ [PyCharm](https://www.jetbrains.com/pycharm/) và [Mypy](http://mypy-lang.org/)), nên tỏ ra hơi thừa thãi, đối với OIer lại càng chỉ cần biết qua. Có thể thiết lập chú thích kiểu cho tham số và giá trị trả về của hàm theo cách sau:

```python
def headline(
    text,  # type: str
    width=80,  # type: int
    fill_char="-",  # type: str
):  # type: (...) -> str
    return f"{text.title()}".center(width, fill_char)


print(headline("type comments work", width=40))
```

Ngoài tham số hàm, biến cũng có thể được chú thích kiểu; có thể dùng `__annotations__` để xem tất cả chú thích kiểu trong hàm. Chú thích kiểu cho biến mang lại cho Python tính chất của ngôn ngữ tĩnh, tức là tách biệt khai báo và gán giá trị:

```pycon
>>> nothing: str
>>> nothing
NameError: name 'nothing' is not defined

>>> __annotations__
{'nothing': <class 'str'>}
```

## Decorator

Decorator là một hàm nhận vào một hàm hoặc phương thức làm tham số duy nhất và trả về một hàm hoặc phương thức mới, trong đó tích hợp hàm hoặc phương thức đã được trang trí kèm theo một số chức năng bổ sung. Nói ngắn gọn là không cần sửa mã nguồn của hàm mà vẫn có thể tăng thêm chức năng cho hàm. Kiến thức liên quan có thể tham khảo [Tài liệu chính thức](https://docs.python.org/3/glossary.html#term-decorator).

Một số decorator rất thiết thực trong thi đấu, ví dụ như [`lru_cache`](https://docs.python.org/3/library/functools.html#functools.lru_cache), có thể tự động thêm khả năng ghi nhớ (memoization) cho hàm, rất hữu ích trong các thuật toán đệ quy:

`@lru_cache(maxsize=128,typed=False)`

-   Có 2 tham số truyền vào là `maxsize` và `typed`; nếu không truyền thì giá trị mặc định của `maxsize` là 128, giá trị mặc định của `typed` là `False`.
-   Trong đó tham số `maxsize` biểu thị dung lượng của bộ nhớ đệm LRU, tức số lượng kết quả tối đa có thể lưu đệm của phương thức được trang trí. Nếu giá trị tham số này là 128, nghĩa là phương thức được trang trí có thể lưu đệm tối đa 128 kết quả trả về; nếu truyền `maxsize` là `None` thì nghĩa là có thể lưu đệm vô hạn kết quả.
-   Nếu `typed` được đặt thành `True`, các tham số hàm khác kiểu sẽ được lưu đệm riêng biệt, ví dụ `f(3)` và `f(3.0)` sẽ được lưu đệm hai lần.

Dưới đây là ví dụ sử dụng `lru_cache` để tối ưu việc tính dãy số Fibonacci:

```python
from functools import lru_cache


@lru_cache(maxsize=None)
def fib(n):
    if n < 2:
        return n
    return fib(n - 1) + fib(n - 2)
```

## Các thư viện tích hợp thường dùng

Ở đây giới thiệu một số thư viện tích hợp có thể dùng đến khi viết thuật toán; cách dùng cụ thể có thể tự tìm kiếm hoặc đọc [Tài liệu chính thức](https://docs.python.org/3/library/index.html).

| Tên thư viện                                                        | Công dụng                                            |
| ------------------------------------------------------------------- | ---------------------------------------------------- |
| [`array`](https://docs.python.org/3/library/array.html)             | Mảng có độ dài cố định                               |
| [`argparse`](https://docs.python.org/3/library/argparse.html)       | Xử lý tham số dòng lệnh                              |
| [`bisect`](https://docs.python.org/3/library/bisect.html)           | Tìm kiếm nhị phân                                    |
| [`collections`](https://docs.python.org/3/library/collections.html) | Từ điển có thứ tự, hàng đợi hai đầu và các CTDL khác |
| [`fractions`](https://docs.python.org/3/library/fractions.html)     | Số hữu tỉ                                            |
| [`heapq`](https://docs.python.org/3/library/heapq.html)             | Hàng đợi ưu tiên dựa trên heap                       |
| [`io`](https://docs.python.org/3/library/io.html)                   | Luồng tệp, luồng bộ nhớ                              |
| [`itertools`](https://docs.python.org/3/library/itertools.html)     | Iterator                                             |
| [`math`](https://docs.python.org/3/library/math.html)               | Hàm toán học                                         |
| [`os.path`](https://docs.python.org/3/library/os.html)              | Đường dẫn hệ thống, v.v.                             |
| [`random`](https://docs.python.org/3/library/random.html)           | Số ngẫu nhiên                                        |
| [`re`](https://docs.python.org/3/library/re.html)                   | Biểu thức chính quy                                  |
| [`struct`](https://docs.python.org/3/library/struct.html)           | Chuyển đổi cấu trúc và dữ liệu nhị phân              |
| [`sys`](https://docs.python.org/3/library/sys.html)                 | Thông tin hệ thống                                   |

## So sánh C++ và Python qua bài tập ví dụ

??? note "[Bài tập ví dụ Luogu P4779 【Mẫu】 Đường đi ngắn nhất từ một nguồn (Bản chuẩn)](https://www.luogu.com.cn/problem/P4779)"
    Cho một đồ thị có hướng có trọng số không âm gồm $n(1 \leq n \leq 10^5)$ đỉnh và $m(1 \leq m \leq 2\times 10^5)$ cạnh, hãy tính khoảng cách từ $s$ đến mỗi đỉnh. Dữ liệu đảm bảo có thể đi từ $s$ đến mọi đỉnh bất kỳ.

### Khai báo hằng số

=== "C++"
    ```cpp
    #include <cstdio>
    #include <cstring>
    #include <queue>
    #include <vector>
    using namespace std;
    constexpr int N = 1e5 + 5, M = 2e5 + 5;
    ```

=== "Python"
    ```python
    try:  # Nạp mô-đun hàng đợi ưu tiên
        import Queue as pq  # python version < 3.0
    except ImportError:
        import queue as pq  # python3.*
    
    N = int(1e5 + 5)
    M = int(2e5 + 5)
    INF = 0x3F3F3F3F
    ```

### Khai báo struct Forward Star và các biến khác

=== "C++"
    ```cpp
    struct qxx {
      int nex, t, v;
    };
    
    qxx e[M];
    int h[N], cnt;
    
    void add_path(int f, int t, int v) { e[++cnt] = qxx{h[f], t, v}, h[f] = cnt; }
    
    using pii = pair<int, int>;
    priority_queue<pii, vector<pii>, greater<pii>> q;
    int dist[N];
    ```

=== "Python"
    ```python
    class qxx:  # Lớp Forward Star (struct)
        def __init__(self):
            self.nex = 0
            self.t = 0
            self.v = 0
    
    
    e = [qxx() for i in range(M)]  # Danh sách liên kết
    h = [0 for i in range(N)]
    cnt = 0
    
    dist = [INF for i in range(N)]
    q = (
        pq.PriorityQueue()
    )  # Định nghĩa hàng đợi ưu tiên, mặc định min-heap theo phần tử đầu tiên
    
    
    def add_path(f, t, v):  # Thêm cạnh vào Forward Star
        # Nếu muốn sửa biến toàn cục, phải dùng global để khai báo
        global cnt, e, h
        # Câu lệnh xuất khi debug, nhiều biến dùng tuple
        # print("add_path(%d,%d,%d)" % (f,t,v))
        cnt += 1
        e[cnt].nex = h[f]
        e[cnt].t = t
        e[cnt].v = v
        h[f] = cnt
    ```

### Thuật toán Dijkstra

=== "C++"
    ```cpp
    void dijkstra(int s) {
      memset(dist, 0x3f, sizeof(dist));
      dist[s] = 0, q.push(make_pair(0, s));
      while (q.size()) {
        pii u = q.top();
        q.pop();
        if (dist[u.second] < u.first) continue;
        for (int i = h[u.second]; i; i = e[i].nex) {
          const int &v = e[i].t, &w = e[i].v;
          if (dist[v] <= dist[u.second] + w) continue;
          dist[v] = dist[u.second] + w;
          q.push(make_pair(dist[v], v));
        }
      }
    }
    ```

=== "Python"
    ```python
    def nextedgeid(u):  # Generator, có thể dùng trong vòng lặp for
        i = h[u]
        while i:
            yield i
            i = e[i].nex
    
    
    def dijkstra(s):
        dist[s] = 0
        q.put((0, s))
        while not q.empty():
            u = q.get()  # Hàm get sẽ tiện tay xóa luôn phần tử tương ứng trong heap
            if dist[u[1]] < u[0]:
                continue
            for i in nextedgeid(u[1]):
                v = e[i].t
                w = e[i].v
                if dist[v] <= dist[u[1]] + w:
                    continue
                dist[v] = dist[u[1]] + w
                q.put((dist[v], v))
    ```

### Hàm main

=== "C++"
    ```cpp
    int n, m, s;
    
    int main() {
      scanf("%d%d%d", &n, &m, &s);
      for (int i = 1; i <= m; i++) {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        add_path(u, v, w);
      }
      dijkstra(s);
      for (int i = 1; i <= n; i++) printf("%d ", dist[i]);
      return 0;
    }
    ```

=== "Python"
    ```python
    if __name__ == "__main__":
        # Đọc nhiều số nguyên trên một dòng. Lưu ý nó sẽ đọc vào cả dòng
        n, m, s = map(int, input().split())
        for i in range(m):
            u, v, w = map(int, input().split())
            add_path(u, v, w)
    
        dijkstra(s)
    
        for i in range(1, n + 1):
            print(dist[i], end=" ")
    
        print()
    ```

### Mã nguồn đầy đủ

=== "C++"
    ```cpp
    #include <cstdio>
    #include <cstring>
    #include <queue>
    #include <vector>
    using namespace std;
    constexpr int N = 1e5 + 5, M = 2e5 + 5;
    
    struct qxx {
      int nex, t, v;
    };
    
    qxx e[M];
    int h[N], cnt;
    
    void add_path(int f, int t, int v) { e[++cnt] = qxx{h[f], t, v}, h[f] = cnt; }
    
    using pii = pair<int, int>;
    priority_queue<pii, vector<pii>, greater<pii>> q;
    int dist[N];
    
    void dijkstra(int s) {
      memset(dist, 0x3f, sizeof(dist));
      dist[s] = 0, q.push(make_pair(0, s));
      while (q.size()) {
        pii u = q.top();
        q.pop();
        if (dist[u.second] < u.first) continue;
        for (int i = h[u.second]; i; i = e[i].nex) {
          const int &v = e[i].t, &w = e[i].v;
          if (dist[v] <= dist[u.second] + w) continue;
          dist[v] = dist[u.second] + w;
          q.push(make_pair(dist[v], v));
        }
      }
    }
    
    int n, m, s;
    
    int main() {
      scanf("%d%d%d", &n, &m, &s);
      for (int i = 1; i <= m; i++) {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        add_path(u, v, w);
      }
      dijkstra(s);
      for (int i = 1; i <= n; i++) printf("%d ", dist[i]);
      return 0;
    }
    ```

=== "Python"
    ```python
    try:  # Nạp mô-đun hàng đợi ưu tiên
        import Queue as pq  # python version < 3.0
    except ImportError:
        import queue as pq  # python3.*
    
    N = int(1e5 + 5)
    M = int(2e5 + 5)
    INF = 0x3F3F3F3F
    
    
    class qxx:  # Lớp Forward Star (struct)
        def __init__(self):
            self.nex = 0
            self.t = 0
            self.v = 0
    
    
    e = [qxx() for i in range(M)]  # Danh sách liên kết
    h = [0 for i in range(N)]
    cnt = 0
    
    dist = [INF for i in range(N)]
    q = (
        pq.PriorityQueue()
    )  # Định nghĩa hàng đợi ưu tiên, mặc định min-heap theo phần tử đầu tiên
    
    
    def add_path(f, t, v):  # Thêm cạnh vào Forward Star
        # Nếu muốn sửa biến toàn cục, phải dùng global để khai báo
        global cnt, e, h
        # Câu lệnh xuất khi debug, nhiều biến dùng tuple
        # print("add_path(%d,%d,%d)" % (f,t,v))
        cnt += 1
        e[cnt].nex = h[f]
        e[cnt].t = t
        e[cnt].v = v
        h[f] = cnt
    
    
    def nextedgeid(u):  # Generator, có thể dùng trong vòng lặp for
        i = h[u]
        while i:
            yield i
            i = e[i].nex
    
    
    def dijkstra(s):
        dist[s] = 0
        q.put((0, s))
        while not q.empty():
            u = q.get()
            if dist[u[1]] < u[0]:
                continue
            for i in nextedgeid(u[1]):
                v = e[i].t
                w = e[i].v
                if dist[v] <= dist[u[1]] + w:
                    continue
                dist[v] = dist[u[1]] + w
                q.put((dist[v], v))
    
    
    # Nếu bạn chạy trực tiếp mã Python này (không phải được gọi như mô-đun) thì thực thi lệnh
    if __name__ == "__main__":
        # Đọc nhiều số nguyên trên một dòng. Lưu ý nó sẽ đọc vào cả dòng
        n, m, s = map(int, input().split())
        for i in range(m):
            u, v, w = map(int, input().split())
            add_path(u, v, w)
    
        dijkstra(s)
    
        for i in range(1, n + 1):
            # Cả hai cú pháp xuất đều có thể dùng được
            print("{}".format(dist[i]), end=" ")
            # print("%d" % dist[i],end=' ')
    
        print()  # Xuống dòng ở cuối
    ```

## Tài liệu tham khảo

1.  [Python Documentation](https://www.python.org/doc/)
2.  [Hướng dẫn Python chính thức (tiếng Trung)](https://docs.python.org/zh-cn/3/tutorial/)
3.  [Learn Python3 In Y Minutes](https://learnxinyminutes.com/docs/python3/)
4.  [Real Python Tutorials](https://realpython.com/)
5.  [Hướng dẫn Python của Liêu Tuyết Phong](https://www.liaoxuefeng.com/wiki/1016959663602400/)
6.  [GeeksforGeeks: Python Tutorials](https://www.geeksforgeeks.org/python-programming-language/)

## Tài liệu tham khảo và chú thích

[^ref1]: [2. Trình thông dịch Python — Tài liệu Python 3](https://docs.python.org/zh-cn/3/tutorial/interpreter.html#id1)

[^ref2]: [Hướng dẫn Unicode — Tài liệu Python 3](https://docs.python.org/zh-cn/3/howto/unicode.html#the-string-type)
