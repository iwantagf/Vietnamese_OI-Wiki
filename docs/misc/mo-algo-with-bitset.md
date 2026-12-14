author: StudyingFather, Backl1ght, countercurrent-time, Ir1d, greyqz, MicDZ, ouuan

bitset thường được dùng cho các bài toán kiểm tra và thống kê khó duy trì bằng các cấu trúc dữ liệu thông thường, trong khi Mo's Algorithm có thể duy trì các thông tin trên đoạn khó duy trì bằng cấu trúc dữ liệu thông thường. Việc kết hợp cả hai giúp tận dụng đồng thời ưu điểm của cả hai phương pháp.

## Bài tập ví dụ [「Ynoi2016」Rơi xuống hang thỏ](https://www.luogu.com.cn/problem/P4688)

Bài toán này hoàn toàn phù hợp với đặc điểm kết hợp Mo's Algorithm và bitset đã nêu ở trên. Ta có thể dùng bitset để lưu trữ tất cả các giá trị đã xuất hiện trong mỗi đoạn, khi đó đáp án của một bộ truy vấn chính là tổng độ dài của tất cả các đoạn trừ đi số lượng phần tử giao nhau của cả ba đoạn $\times 3$.

Tuy nhiên, khi sử dụng bitset trong Mo's Algorithm, ta cũng cần điều chỉnh thuật toán cho phù hợp với đặc tính của bitset:

1.  bitset không xử lý tốt trường hợp xuất hiện đồng thời nhiều phần tử có cùng giá trị. Ta có thể lấy tổng của giá trị đã rời rạc hóa của phần tử hiện tại và số lần xuất hiện của nó trong đoạn hiện tại làm đối tượng chèn vào bitset.
2.  Khi sử dụng Mo's Algorithm thông thường, ta có thể không để ý đến thứ tự của 4 thao tác di chuyển con trỏ, nên trong quá trình di chuyển con trỏ có thể xảy ra trường hợp đầu mút trái nằm bên phải đầu mút phải, khiến độ dài đoạn bị âm và dẫn đến số lượng phần tử bị âm. Điều này không gây ảnh hưởng trong các trường hợp khác, nhưng trong bài toán này, phần tử được chèn vào bitset phụ thuộc vào số lượng phần tử, vì vậy ta cần chú ý thứ tự của 4 thao tác di chuyển con trỏ: viết các câu lệnh di chuyển con trỏ trái sang trái và con trỏ phải sang phải lên trước để tránh chèn số âm vào bitset.
3.  Mặc dù bitset tốn ít bộ nhớ, nhưng vẫn khó có thể chịu được quy mô dữ liệu $10 ^ 5 \times 10 ^ 5$. Do đó, ta cần chia các truy vấn thành một số lượng hằng số các khối để xử lý riêng biệt, đảm bảo độ phức tạp thời gian không đổi trong khi bộ nhớ vừa đủ dùng.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/misc/code/mo-algo-with-bitset/mo-algo-with-bitset_1.cpp"
    ```

## Bài tập luyện tập

-   [Ước nguyện của kẻ khốn nạn thanh thuần](https://www.luogu.com.cn/problem/P3674)
-   [「Ynoi2017」Cánh đồng ngô của Yuno](https://www.luogu.com.cn/problem/P5355)
-   [「Ynoi2011」WBLT](https://www.luogu.com.cn/problem/P5313)
