author: Ir1d, TianyiQ, GWBailang553

## Giới thiệu

Thuật toán tăng dần ngẫu nhiên (Random Incremental Algorithm) là một thuật toán quan trọng trong hình học tính toán; thuật toán này không đòi hỏi nhiều kiến thức lý thuyết, có độ phức tạp thời gian thấp và phạm vi ứng dụng rộng rãi.

Tư tưởng của phương pháp tăng dần (Incremental Algorithm) tương tự như quy nạp toán học dạng thứ nhất: bản chất của nó là quy một bài toán về bài toán con có kích thước nhỏ hơn đúng một bậc, sau khi giải xong bài toán con thì thêm đối tượng hiện tại vào. Viết dưới dạng hệ thức truy hồi là:

$$
T(n)=T(n-1)+g(n)
$$

Phương pháp tăng dần có hình thức súc tích, có thể áp dụng cho nhiều bài toán hình học.

Phương pháp tăng dần thường được kết hợp với ngẫu nhiên hóa, tạo thành phương pháp tăng dần ngẫu nhiên.

Ý tưởng của phương pháp tăng dần ngẫu nhiên là: mỗi khi thêm một đối tượng mới, nếu kết quả bị thay đổi thì tiến hành tính toán lại cục bộ. Do đó, phương pháp tăng dần ngẫu nhiên thường yêu cầu có thể kiểm tra nhanh việc thêm một phần tử có làm thay đổi kết quả hay không, đồng thời kỳ vọng số lần thay đổi kết quả theo thứ tự ngẫu nhiên phải nhỏ.

Phương pháp tăng dần ngẫu nhiên thường được dùng để giải bài toán [Đường tròn bao nhỏ nhất](smallest-enclosing-circle.md), và cũng có thể dùng để giải các bài toán như giao nửa không gian, bao lồi nhiều chiều, phân chia tam giác Delaunay ngẫu nhiên, v.v.

## Bài tập

[Đường tròn bao nhỏ nhất](https://www.luogu.com.cn/problem/P1742)

[「HNOI2012」Bắn cung](https://www.luogu.com.cn/problem/P3222)

[CodeForces 442E](https://codeforces.com/problemset/problem/442/E)

## Tài liệu tham khảo và đọc thêm

[Thuật toán tăng dần ngẫu nhiên - Xie Yilun](https://github.com/hzwer/shareOI/blob/master/%E8%AE%A1%E7%AE%97%E5%87%A0%E4%BD%95/%E9%9A%8F%E6%9C%BA%E5%A2%9E%E9%87%8F%E7%AE%97%E6%B3%95_%E8%A7%A3%E8%BD%B6%E4%BC%A6.pdf)

<https://www.cnblogs.com/aininot260/p/9635757.html>

<https://blog.csdn.net/u014609452/article/details/62039612>

[Phân chia tam giác Delaunay ngẫu nhiên](https://zhuanlan.zhihu.com/p/364390356)
