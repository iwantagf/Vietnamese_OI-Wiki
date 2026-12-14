Trang này sẽ giới thiệu ngắn gọn về thuật toán mô phỏng.

## Giới thiệu

Mô phỏng là việc sử dụng máy tính để mô phỏng lại các thao tác được yêu cầu trong đề bài.

Các bài toán mô phỏng thường có đặc điểm là lượng code lớn, nhiều thao tác và ý tưởng phức tạp. Do lượng code lớn, thường rất khó tìm lỗi (debug); nếu viết sai trong lúc thi thì sẽ rất tốn thời gian.

## Kỹ thuật

Khi làm các bài tập mô phỏng, việc tuân theo những lời khuyên dưới đây có thể giúp tăng tốc độ làm bài:

-   Trước khi bắt tay vào viết code, hãy viết ra giấy nháp chi tiết nhất có thể quy trình cần cài đặt.
-   Trong code, hãy cố gắng mô-đun hóa từng phần, viết thành hàm, struct hoặc class.
-   Đối với một số khái niệm có thể dùng lặp lại nhiều lần, có thể quy đổi thống nhất để thuận tiện xử lý: ví dụ, một bài cho định dạng «YY-MM-DD Giờ:Phút», hãy tách nó vào một hàm và xử lý thành giây, điều này sẽ giảm sự nhầm lẫn.
-   Khi debug, hãy debug theo từng khối. Lợi ích của việc mô-đun hóa là có thể dễ dàng kiểm tra và gỡ lỗi riêng lẻ từng phần.
-   Khi viết code nhất định phải có tư duy rõ ràng, đừng nghĩ đến đâu viết đến đó, hãy viết theo đúng các bước đã vạch ra trên giấy.

Thực tế, các bước trên cũng rất hữu ích khi giải quyết những dạng bài toán khác.

## Phân tích bài tập ví dụ

???+ note "[Climbing Worm](https://open.kattis.com/problems/climbingworm)"
    Một con sâu có chiều dài không đáng kể nằm ở đáy một cái giếng sâu $n$ inch. Mỗi lần nó bò lên $u$ inch, nhưng phải nghỉ một lần mới có thể tiếp tục bò lên. Trong lúc nghỉ, nó bị trượt xuống $d$ inch. Sau đó, nó lặp lại quá trình bò lên và nghỉ ngơi. Hỏi con sâu cần bò lên ít nhất bao nhiêu lần để ra khỏi miệng giếng? Nếu sau khi bò xong con sâu vừa chạm đúng đỉnh giếng, ta cũng coi như nó đã bò ra khỏi miệng giếng.

??? note "Hướng dẫn giải"
    Bài toán đảm bảo con sâu có thể bò ra khỏi miệng giếng, tức là $u\ge n$ hoặc $u>d$. Với điều kiện này, ta có thể mô phỏng trực tiếp. Dùng một vòng lặp để lặp lại quá trình bò giếng của con sâu, khi độ cao bò được lớn hơn hoặc bằng độ sâu của giếng thì thoát khỏi vòng lặp.

??? note "Code tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/basic/code/simulate/simulate_1.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/basic/code/simulate/simulate_1.py"
        ```
    
    === "Java"
        ```java
        --8<-- "docs/basic/code/simulate/simulate_1.java"
        ```

## Bài tập

-   [「NOIP2014」Oẳn tù tì phiên bản The Big Bang Theory - Universal Online Judge](https://uoj.ac/problem/15)
-   [「OpenJudge 3750」World of Warcraft](http://bailian.openjudge.cn/practice/3750/)
-   [「SDOI2010」Trư Quốc Sát - LibreOJ](https://loj.ac/problem/2885)
