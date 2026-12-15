# QUY TẮC DỊCH THUẬT OI-WIKI SANG TIẾNG VIỆT

Tài liệu này quy định chuẩn mực bắt buộc cho việc dịch toàn bộ kho lưu trữ `oi-wiki/oi-wiki` (tiếng Trung) sang tiếng Việt, áp dụng cho 3 nhóm tệp: **Tài liệu Markdown (`.md`)**, **Mã nguồn (`code/`)**, và **`README.md`**.

---

## 1. Quy tắc dịch Tài liệu Markdown (`docs/**/*.md`)

* **Dịch đầy đủ, trung thực:** Dịch toàn bộ nội dung sang tiếng Việt tự nhiên, súc tích, chuẩn xác về mặt toán học và thuật toán. Tuyệt đối **KHÔNG** tóm tắt, bỏ sót đoạn văn hay ví dụ nào.
* **Bảo toàn 100% cú pháp Markdown & MkDocs:**
  * Giữ nguyên YAML frontmatter (`--- ... ---`), cấp tiêu đề (`#`, `##`, `###`), mức thụt lề (indentation), bảng, đường dẫn nội bộ, đường dẫn ảnh và các thẻ nhúng mã nguồn `--8<-- "docs/..."`. Khi đổi một tiêu đề đã xuất bản, giữ ID hiện tại bằng `{ #id-cu }`.
  * Giữ nguyên cú pháp admonition và tab (`???+ note`, `!!! warning`, `=== "C++"`, `=== "Python"`). Chỉ dịch phần tiêu đề tiếng Trung nằm trong dấu ngoặc kép (ví dụ: `???+ note "实现"` → `???+ note "Cài đặt"`, `???+ note "例题"` → `???+ note "Bài tập ví dụ"`).
  * Không sửa bất kỳ khối code nào nằm trong cặp dấu `` ```...``` `` (chỉ dịch comment tiếng Trung bên trong nếu có).
* **Bảo toàn 100% công thức LaTeX:**
  * Giữ nguyên mọi biểu thức toán học trong `$...$` và `$$...$$`, không thay đổi tên biến, chỉ số hay lệnh LaTeX.
  * Chỉ dịch phần chữ tiếng Trung nằm bên trong `\text{...}` hoặc `\mathrm{...}` (nếu có).
* **Quy ước thuật ngữ Lập trình thi đấu (CP / OI / ICPC):**
  * **Dịch sang tiếng Việt chuẩn:**
    * 动态规划 → Quy hoạch động (DP)
    * 二分 / 二分答案 → Tìm kiếm nhị phân / Chặt nhị phân kết quả
    * 贪心 → Tham lam | 模拟 → Mô phỏng | 枚举 → Duyệt / Vét cạn
    * 分治 → Chia để trị
    * 复杂度 / 均摊分析 → Độ phức tạp / Phân tích khấu hao (Amortized Analysis)
    * 前缀和 / 差分 → Mảng cộng dồn (Prefix Sum) / Mảng hiệu (Difference Array)
    * 最短路 → Đường đi ngắn nhất | 最小生成树 → Cây khung nhỏ nhất (MST)
    * 拓扑排序 → Sắp xếp Topo | 欧拉路径 → Đường đi Euler | 哈密顿路径 → Đường đi Hamilton
    * 强连通分量 → Thành phần liên thông mạnh (SCC) | 双连通分量 → Thành phần song liên thông (BCC)
    * 割点 / 桥 → Khớp / Cầu | 二分图 → Đồ thị hai phía | 匹配 → Cặp ghép
    * 并查集 → DSU (Disjoint Set Union) | 树链剖分 → Heavy-Light Decomposition (HLD)
    * 虚树 → Cây ảo (Virtual Tree) | 点分治 → Phân rã trọng tâm (Centroid Decomposition)
    * 网络流 / 最大流 / 最小割 / 费用流 → Luồng trên mạng / Luồng cực đại / Lát cắt cực tiểu / Luồng cực đại chi phí cực tiểu
    * 凸包 → Bao lồi | 半平面交 → Giao nửa mặt phẳng | 扫描线 → Đường quét (Sweep Line)
    * 质数 / 筛法 / 模 / 同余 → Số nguyên tố / Sàng nguyên tố / Modulo / Đồng dư
    * 博弈论 → Lý thuyết trò chơi | 期望 / 概率 → Kỳ vọng / Xác suất
  * **Giữ nguyên tiếng Anh cho tên riêng thuật toán, cấu trúc dữ liệu đặc thù và viết tắt:**
    * 字符串 / 子串 → `string` / `substring`. Dùng “dãy con” (`subsequence`) cho các phần tử giữ nguyên thứ tự tương đối. Giữ “chuỗi” trong các cụm như “chuỗi lũy thừa” và “chuỗi điều hòa”.
    * 倍增 / 树状数组 / 线段树 / 可持久化 → Binary Lifting / Fenwick Tree (BIT) / Segment Tree / persistent.
    * Dùng `Heap Sort`, `Simulated Annealing`, `automaton`, `Suffix Tree`, `lazy tag`, `Constant Folding` và `Strength Reduction`. Giải thích thuật ngữ bằng tiếng Việt khi xuất hiện lần đầu nếu cần.
    * `DFS`, `BFS`, `LCA`, `KMP`, `Z-function`, `Trie`, `AC Automaton`, `SAM`, `Suffix Array`, `Manacher`, `Hash`.
    * `Treap`, `Splay`, `FHQ-Treap`, `Link-Cut Tree (LCT)`, `K-D Tree`, `Li Chao Tree`, `Cartesian Tree`, `Sparse Table`, `ODT`.
    * `FFT`, `NTT`, `FWT`, `CDQ`, `Mo's Algorithm`, `Slope Trick`, `WQS Binary Search`.
    * Tên các dạng DP giữ tiếng Anh, không dịch sát nghĩa đen: 背包 → `Knapsack` (`DP Knapsack`, `bài toán Knapsack`, `Knapsack 0-1`, `Knapsack không giới hạn`, `Knapsack hữu hạn`, `Knapsack hỗn hợp`...; riêng cái túi theo nghĩa đen trong đề bài viết là «túi»), 状压 DP → `Bitmask DP`, 数位 DP → `Digit DP`, 插头 DP → `Plug DP`, 动态 DP → `Dynamic DP`, DP 套 DP → `DP of DP`.
    * Không dịch «ba lô», «balo», «cái túi» cho tên bài toán; không dịch «DP động», «DP chữ số», «DP lồng DP».
    * `Constructive Algorithms` (构造), `Rotating Calipers` (旋转卡壳), `Dominator Tree` (支配树), `Triangulation` (三角剖分).
    * `Dijkstra`, `Bellman-Ford`, `SPFA`, `Floyd`, `Tarjan`, `Kosaraju`, `Dinic`, `ISAP`, `Kruskal`, `Prim`, `Boruvka`.
* **Không đặt dấu câu toàn chiều rộng (`，`, `．`, `：`, `（）`, `－`) trong văn bản tiếng Việt hay trong công thức;** đổi sang dấu ASCII. Font toán không có các ký tự này nên công thức sẽ hiển thị lệch.

---

## 2. Quy tắc dịch Mã nguồn (`docs/**/code/*.{cpp,cc,c,h,hpp,py,java}`)

* **Kiểm tra trước khi sửa:** Nếu file mã nguồn **không chứa ký tự tiếng Trung**, giữ nguyên / copy thẳng, không đụng vào file.
* **Chỉ dịch chú thích (Comments):** Nếu file có comment tiếng Trung (`//`, `/* ... */`, `#`), **chỉ dịch nội dung comment** sang tiếng Việt súc tích, đúng ngữ cảnh thuật toán.
* **Tuyệt đối không sửa code:** Không thay đổi tên biến, tên hàm, cấu trúc dữ liệu, thư viện, logic, định dạng hay thụt lề. Không tự ý refactor hay tối ưu lại code gốc.
* Không bọc nội dung file code trong dấu `` ``` `` khi ghi ra đĩa.

---

## 3. Quy tắc viết lại `README.md`

Viết lại file `README.md` gốc sang tiếng Việt cho dự án bản dịch này với đầy đủ các nội dung sau:
1. **Giới thiệu nguồn:** Nêu rõ đây là bản dịch tiếng Việt phi chính thức từ kho lưu trữ gốc **OI-Wiki** (`[https://github.com/oi-wiki/oi-wiki](https://github.com/oi-wiki/oi-wiki)`).
2. **Mục đích dự án:** Nhấn mạnh dự án hoàn toàn **phi lợi nhuận**, chỉ phục vụ mục đích học tập, tra cứu và ôn luyện Lập trình thi đấu (OI / ICPC).
3. **Công cụ dịch thuật:** Ghi rõ nội dung được dịch với sự hỗ trợ của mô hình AI (ghi đúng tên model/agent thực tế đã sử dụng), lưu ý rằng bản dịch có thể còn sai sót nhỏ về văn phong hoặc thuật ngữ và hoan nghênh cộng đồng góp ý / mở Pull Request để hoàn thiện.
4. **Bản quyền & Giấy phép:** Giữ nguyên thông tin bản quyền, ghi công tác giả OI-Wiki gốc và giấy phép phát hành gốc (`CC BY-SA 4.0` cho nội dung, `MIT` cho mã nguồn).

---

## 4. Tài nguyên tĩnh & Nguyên tắc xuất file

* **Tài nguyên tĩnh** (ảnh `.png/.svg/.jpg`, test mẫu `.in/.ans`, `.css`, `.js`, `.tex`...): Giữ nguyên hoặc copy đúng cấu trúc thư mục tương ứng để đảm bảo build MkDocs không bị lỗi thiếu file.
* **Đầu ra sạch:** Khi ghi file, chỉ xuất đúng nội dung đã dịch, không chèn lời chào, giải thích hay ghi chú thừa của AI vào trong file.
