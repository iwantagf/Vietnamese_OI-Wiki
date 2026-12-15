## Giới thiệu

Thuật toán leo đồi (Hill Climbing) là một phương pháp chọn lọc tối ưu cục bộ sử dụng kỹ thuật heuristic, là một cải tiến của tìm kiếm theo chiều sâu (DFS), tận dụng thông tin phản hồi để hỗ trợ đưa ra quyết định tạo nghiệm.

Nói một cách trực quan, khi hiện tại chưa thể đi thẳng đến nghiệm tối ưu, nhưng có thể đánh giá được trong hai nghiệm thì nghiệm nào tốt hơn, ta sẽ dựa vào các thông tin phản hồi để sinh ra một nghiệm khả dĩ mới.

Do đó, ở mỗi bước, thuật toán leo đồi tìm một phương án mới ở vùng lân cận của phương án tối ưu hiện tại $x$. Nếu nghiệm mới $x'$ tốt hơn, ta chuyển sang $x'$; ngược lại thì giữ nguyên.

Thuật toán này hiển nhiên khả thi đối với hàm đơn đỉnh.

Q: Đã biết là hàm đơn đỉnh rồi thì tại sao không dùng tìm kiếm tam phân?

A: Ưu điểm của thuật toán leo đồi nằm ở chỗ khi bạn chưa biết cách cài đặt lời giải chuẩn (thường gặp trong các bài toán hình học tính toán hoặc toán học hóc búa), hoặc bản thân số chiều trạng thái quá lớn khiến việc viết chia để trị trở nên khó khăn (chẳng hạn Ví dụ 2 có thể dùng tìm kiếm nhị phân để hoàn thành lời giải chuẩn hợp lệ), thì thuật toán này có thể tìm ra nghiệm tối ưu thông qua tính toán rất đơn giản theo kiểu vét cạn.

Tuy nhiên, đối với đa số các hàm cần giải, thuật toán leo đồi rất dễ rơi vào một nghiệm tối ưu cục bộ, như hình dưới đây (nghiệm tối ưu toàn cục là $\color{green}{\Uparrow}$, trong khi nghiệm tối ưu mà thuật toán leo đồi có thể tìm thấy là $\color{red}{\Downarrow}$).

![](./images/hill-climbing.svg)

## Cài đặt cụ thể

Thuật toán leo đồi thường đưa thêm tham số nhiệt độ (tương tự như Simulated Annealing). Ví von một chút, thuật toán leo đồi giống như một chú thỏ say rượu đang nhảy trên núi: mỗi lần nó đều nhảy về phía mà nó cho là cao hơn (thường chỉ là một xu hướng không chính xác); hiển nhiên có lúc nó có thể nhảy một phát lên đỉnh núi, nhưng cũng có thể nhảy quá đà sang phía bên kia. Không sao cả, sau khi nhảy lố sang bên kia thì chú thỏ lại nhảy ngược trở về. Rõ ràng quá trình này khá vô ích vì chú thỏ sẽ mãi không tìm được lối ra, nên trong quá trình đó chú thỏ dần bình tĩnh lại và nhảy cẩn trọng hơn ở mỗi bước, thu hẹp khoảng cách nhảy để tiến tới điểm tối ưu phù hợp.

Quá trình chú thỏ dần tỉnh táo lại chính là quá trình giảm nhiệt, tức là tham số nhiệt độ sẽ giảm dần liên tục trong quá trình leo đồi.

Về hệ số giảm nhiệt: tham số giảm nhiệt là một hằng số nhỏ hơn $1$ một chút, thường được chọn trong khoảng $[0.985, 0.999]$.

## Bài tập ví dụ

???+ example "[「JSOI2008」Bộ sinh không gian hình cầu](https://www.luogu.com.cn/problem/P4035)"
    Cho $n + 1$ điểm trong không gian $n$ chiều, biết rằng chúng cùng nằm trên một mặt cầu $n$ chiều, hãy tìm tâm mặt cầu. $n \leq 10$, giá trị tuyệt đối của các tọa độ không vượt quá $20000$.

??? note "Lời giải"
    Đây rõ ràng là một hàm đơn đỉnh, có thể giải bằng thuật toán leo đồi. Quy trình thuật toán của bài này:
    
    1.  Khởi tạo tâm mặt cầu là trọng tâm của các điểm đã cho (tức là tọa độ ở mỗi chiều bằng trung bình cộng tọa độ tương ứng của tất cả các điểm đã cho) để giảm số lượng bước duyệt.
    2.  Với tâm mặt cầu hiện tại, tính giá trị trung bình của khoảng cách Euclid từ mỗi điểm đã biết đến tâm mặt cầu này.
    3.  Duyệt qua tất cả các điểm đã biết. Lưu lại một giá trị thay đổi $\textit{cans}$ (ghi riêng cho từng chiều): đối với khoảng cách Euclid của mỗi điểm, nếu lớn hơn giá trị trung bình thì cộng thêm phần chênh lệch vào giá trị thay đổi, ngược lại thì trừ đi. Thực tế không cần xét bài toán so sánh lớn nhỏ này, chỉ cần bỏ qua trị tuyệt đối và tính trực tiếp bằng tọa độ là được. Quá trình này có thể hình dung như một tâm mặt cầu mới bị đẩy qua đẩy lại trong không gian: gặp điểm quá xa thì kéo nhẹ về phía điểm đó một chút, gặp điểm quá gần thì đẩy ra xa theo hướng ngược lại một chút.
    4.  Nhân $\textit{cans}$ vừa ghi nhận với nhiệt độ, cập nhật tâm mặt cầu rồi quay lại bước 2.
    5.  Kết thúc khi nhiệt độ nhỏ hơn một ngưỡng cho trước.
    
    Do đó, khi cập nhật tâm mặt cầu, ta không cộng trực tiếp giá trị thay đổi mà phải cộng tích của giá trị thay đổi với nhiệt độ.
    
    Không phải bài toán leo đồi nào cũng có thể giải cụ thể bằng nhiệt độ như vậy, đây chỉ là một ví dụ.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/misc/code/hill-climbing/hill-climbing_1.cpp"
    ```

???+ example "[「BZOJ 3680」Đánh bại XXX](https://hydro.ac/p/bzoj-P3680)"
    Tìm điểm dạng Fermat có trọng số của $n$ điểm.

??? note "Lời giải"
    Khung giải tương tự, có vận dụng một chút kiến thức vật lý.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/misc/code/hill-climbing/hill-climbing_2.cpp"
    ```

## Tối ưu hóa

Rất dễ nhận thấy rằng, để thu được đáp án tốt nhất có thể, ta có thể chạy leo đồi nhiều lần. Các cách làm gồm thay đổi trạng thái ban đầu / thay đổi tham số giảm nhiệt / thay đổi nhiệt độ ban đầu, v.v., sau đó lưu một biến nghiệm tối ưu toàn cục để ghi nhận đáp án. Sau mỗi lần leo đồi kết thúc, cập nhật nghiệm tối ưu toàn cục.

Vấn đề có thể phát sinh khi xử lý theo cách này là vượt quá giới hạn thời gian (TLE); trong kỳ thi chính thức hãy tự tạo bộ test lớn để kiểm tra và tinh chỉnh tham số.

## Nhược điểm

Thực ra nhược điểm của thuật toán leo đồi đã được đề cập ở trên: nó rất dễ bị kẹt tại một nghiệm tối ưu cục bộ. Khi hàm mục tiêu không phải là hàm đơn đỉnh, nhược điểm này là chí mạng. Vì vậy chúng ta cần giới thiệu [**Simulated Annealing**](./simulated-annealing.md).
