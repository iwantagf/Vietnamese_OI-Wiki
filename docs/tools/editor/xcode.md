author: shenyouran, Xeonacid, StudyingFather, CoelacanthusHex

## Giới thiệu

Xcode là một môi trường phát triển tích hợp (IDE) chạy trên macOS, được phát triển bởi Apple Inc.

## Cài đặt

### Phương pháp 1

Mở App Store có sẵn trên máy Mac (hoặc thử [liên kết nhanh](https://apps.apple.com/cn/app/xcode/id497799835?mt=12)) để tải xuống Xcode. Nhấn Nhận (Get), sau đó nhập mật khẩu tài khoản Apple để bắt đầu tải xuống và cài đặt.

![](images/xcode-1.jpg)

### Phương pháp 2

Truy cập [trang tải xuống dành cho nhà phát triển của Apple](https://developer.apple.com/download/more/), đăng nhập bằng tài khoản Apple, sau đó tìm gói cài đặt phiên bản ổn định mới nhất của Xcode (tức là phiên bản mới nhất không chứa Beta, ở đây là 11.6):

![](images/xcode-2.jpg)

Nhấp vào tên tệp màu xanh lam trong hộp thoại bật lên để tải xuống. Sau khi nhận được tệp nén, hãy giải nén bằng công cụ có sẵn của hệ thống để thu được tệp Xcode.app. Di chuyển tệp này vào thư mục \[Applications] (Ứng dụng) là có thể sử dụng.

## Cấu hình cơ bản

Khi mở Xcode lần đầu tiên, bạn có thể gặp cửa sổ bật lên sau:

![](images/xcode-3.jpg)

Cửa sổ này là trình hướng dẫn cài đặt các thành phần của Xcode. Chỉ cần nhấp vào `Install` và nhập mật khẩu người dùng hiện tại.

Sau khi cài đặt xong, phía bên trái giao diện sẽ hiển thị:

![](images/xcode-4.jpg)

Nhấp vào `Create a new Xcode project` (Tạo một dự án Xcode mới), sau đó chọn `Command Line Tool` (Công cụ dòng lệnh) trong mục `macOS` ở phía trên và nhấp vào `Next` ở góc dưới bên phải.

![](images/xcode-5.jpg)

Tiếp theo, chúng ta có thể đặt tên cho dự án, nhưng quan trọng nhất là chọn ngôn ngữ cho dự án. Tùy theo nhu cầu của mình, chúng ta có thể chọn C hoặc C++ ở mục `Language` phía dưới cùng:

![](images/xcode-6.jpg)

Thư mục của dự án có thể được chọn tùy theo nhu cầu. Sau khi tạo xong, Xcode sẽ tự động mở dự án này và tự động tạo một tệp `main` (phần mở rộng của ngôn ngữ C là `.c`, của ngôn ngữ C++ là `.cpp`).

Nhấp vào tệp này để mở vùng soạn thảo:

![](images/xcode-7.jpg)

Sau khi viết mã nguồn, bạn có thể nhấn ⌘B để biên dịch (Build) và ⌘R để chạy (Run). Sau khi chạy, hãy kéo để hiển thị ba phần:

![](images/xcode-8.jpg)

Thông thường chúng ta chỉ sử dụng \[Vùng soạn thảo] và \[Vùng chạy]. Nếu chương trình có đầu vào, chỉ cần nhập vào \[Vùng chạy] là sẽ nhận được đầu ra. Giao diện hiển thị như sau:

![](images/xcode-9.jpg)

Làm theo cách này, chúng ta có thể chạy bất kỳ chương trình C/C++ đơn lẻ nào.

## Sử dụng tệp tiêu đề vạn năng

Trong quá trình viết mã nguồn, chúng ta có thể phải sử dụng rất nhiều tệp tiêu đề (header). Giải pháp thường dùng là sử dụng tệp tiêu đề vạn năng.

Chúng ta thêm tệp tiêu đề vạn năng ở dòng đầu tiên của mã nguồn, tuy nhiên trong quá trình biên dịch lại báo lỗi: `'bits/stdc++.h' file not found`, tức là không tìm thấy tệp tiêu đề này.

![](images/xcode-10.jpg)

Điều này là do trên macOS mặc định sử dụng [libc++](https://libcxx.llvm.org/) làm trình triển khai thư viện chuẩn C++, trong khi tệp tiêu đề vạn năng `bits/stdc++.h` là tính năng riêng của [GNU libstdc++](https://gcc.gnu.org/onlinedocs/libstdc++/).

Tuy nhiên, chúng ta có thể tự tạo thủ công một tệp tiêu đề vạn năng để sử dụng.

### Bước 1

Mở Terminal (Terminal.app) và đi tới thư mục lưu trữ các tệp tiêu đề của Xcode, tức là:

```bash
cd /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/include/c++/v1
```

Nếu phiên bản Xcode lớn hơn hoặc bằng 12.5, thì

```bash
cd /Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk/usr/include/c++/v1/
```

### Bước 2

Tạo thư mục `bits` và truy cập vào đó:

```bash
mkdir bits
cd bits
```

Dùng vim để tạo tệp stdc++.h:

```bash
vim stdc++.h
```

Giao diện như sau:

![](images/xcode-11.jpg)

Tiếp theo, chúng ta cần chỉnh sửa tệp bằng vim. Nhấn phím i (insert) để vào chế độ chèn/chỉnh sửa (phía dưới sẽ xuất hiện `-- INSERT --`):

![](images/xcode-12.jpg)

Sao chép và dán đoạn mã dưới đây vào Terminal:

??? note "Đoạn mã tệp tiêu đề vạn năng"
    ```cpp
    // C++ includes used for precompiling -*- C++ -*-
    
    // Copyright (C) 2003-2020 Free Software Foundation, Inc.
    //
    // This file is part of the GNU ISO C++ Library.  This library is free
    // software; you can redistribute it and/or modify it under the
    // terms of the GNU General Public License as published by the
    // Free Software Foundation; either version 3, or (at your option)
    // any later version.
    
    // This library is distributed in the hope that it will be useful,
    // but WITHOUT ANY WARRANTY; without even the implied warranty of
    // MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    // GNU General Public License for more details.
    
    // Under Section 7 of GPL version 3, you are granted additional
    // permissions described in the GCC Runtime Library Exception, version
    // 3.1, as published by the Free Software Foundation.
    
    // You should have received a copy of the GNU General Public License and
    // a copy of the GCC Runtime Library Exception along with this program;
    // see the files COPYING3 and COPYING.RUNTIME respectively.  If not, see
    // <http://www.gnu.org/licenses/>.
    
    /** @file stdc++.h
     *  This is an implementation file for a precompiled header.
     */
    
    // 17.4.1.2 Headers
    
    // C
    #ifndef _GLIBCXX_NO_ASSERT
    #include <cassert>
    #endif
    #include <cctype>
    #include <cerrno>
    #include <cfloat>
    #include <ciso646>
    #include <climits>
    #include <clocale>
    #include <cmath>
    #include <csetjmp>
    #include <csignal>
    #include <cstdarg>
    #include <cstddef>
    #include <cstdio>
    #include <cstdlib>
    #include <cstring>
    #include <ctime>
    #include <cwchar>
    #include <cwctype>
    
    #if __cplusplus >= 201103L
    #include <ccomplex>
    #include <cfenv>
    #include <cinttypes>
    #include <cstdbool>
    #include <cstdint>
    #include <ctgmath>
    /* https://stackoverflow.com/a/25892335/15125422 */
    #if defined(__GLIBCXX__) || defined(__GLIBCPP__)
    #include <cstdalign>
    #include <cuchar>
    #endif
    #endif
    
    // C++
    #include <algorithm>
    #include <bitset>
    #include <complex>
    #include <deque>
    #include <exception>
    #include <fstream>
    #include <functional>
    #include <iomanip>
    #include <ios>
    #include <iosfwd>
    #include <iostream>
    #include <istream>
    #include <iterator>
    #include <limits>
    #include <list>
    #include <locale>
    #include <map>
    #include <memory>
    #include <new>
    #include <numeric>
    #include <ostream>
    #include <queue>
    #include <set>
    #include <sstream>
    #include <stack>
    #include <stdexcept>
    #include <streambuf>
    #include <string>
    #include <typeinfo>
    #include <utility>
    #include <valarray>
    #include <vector>
    
    #if __cplusplus >= 201103L
    #include <array>
    #include <atomic>
    #include <chrono>
    #include <codecvt>
    #include <condition_variable>
    #include <forward_list>
    #include <future>
    #include <initializer_list>
    #include <mutex>
    #include <random>
    #include <ratio>
    #include <regex>
    #include <scoped_allocator>
    #include <system_error>
    #include <thread>
    #include <tuple>
    #include <type_traits>
    #include <typeindex>
    #include <unordered_map>
    #include <unordered_set>
    #endif
    
    #if __cplusplus >= 201402L
    #include <shared_mutex>
    #endif
    
    #if __cplusplus >= 201703L
    #include <any>
    #include <charconv>
    // #include <execution>
    #include <filesystem>
    #include <memory_resource>
    #include <optional>
    #include <string_view>
    #include <variant>
    #endif
    
    #if __cplusplus > 201703L
    #include <bit>
    #include <compare>
    #include <concepts>
    #include <numbers>
    #include <ranges>
    #include <span>
    #include <stop_token>
    // #include <syncstream>
    #include <version>
    #endif
    ```

Tệp này có nguồn gốc từ [libstdc++ phiên bản 10.2.0](https://github.com/gcc-mirror/gcc/blob/ee5c3db6c5b2c3332912fb4c9cfa2864569ebd9a/libstdc++-v3/include/precompiled/stdc++.h) và đã được chỉnh sửa một chút để tương thích với libc++.

Nhấn phím <kbd>Esc</kbd> ở góc trên bên trái bàn phím để thoát chế độ chỉnh sửa, sau đó nhập trực tiếp `:wq` và nhấn Enter để lưu tệp.

### Bước 3

Đóng Terminal và quay lại Xcode. Nhấn lại ⌘B/⌘R để biên dịch, bạn sẽ thấy biên dịch thành công:

![](images/xcode-13.jpg)

## Ưu và nhược điểm

Ưu điểm: Được phát triển bởi Apple, phù hợp với người dùng Mac, giao diện đầy đủ và đẹp mắt.

Nhược điểm: Xcode chủ yếu được dùng để phát triển ứng dụng cho hệ sinh thái Apple, nên đối với lập trình thi đấu thì các tính năng khá dư thừa, kích thước gói cài đặt lớn và chỉ có thể sử dụng trên máy Mac.
